#pragma once

// ConfigStore: the save transaction for a config tree.
//
// save():
//   1. Optional validator on a temporary copy of the tree with the new text
//      applied (the app runs `shell.exe -silent -config:check` there). On
//      failure nothing is written.
//   2. Snapshot of the current tree into <backups>/YYYYMMDD-HHMMSS/ with a
//      manifest.json (reason, file hashes), then retention.
//      A file that hasn't changed since the newest snapshot is a hard link to
//      that copy (NTFS), so nothing is written for it; every snapshot still looks
//      like a complete folder and can be deleted on its own. So never write into
//      a snapshot's file, and never link or move one into the config.
//   3. A single-level <file>.bak of every file about to change.
//   4. Atomic writes (temp file in the same folder, FlushFileBuffers,
//      ReplaceFileW, falling back to MoveFileExW REPLACE_EXISTING |
//      WRITE_THROUGH), imports first and the root last, keeping each file's
//      encoding, BOM and line endings.
//   5. Optional verifier on the real tree; on failure (or a failed write)
//      every file is put back as it was.
//
// The tree is every *.nss file under the root's folder, excluding the
// backups folder. A snapshot also keeps the user's other files there (icons in
// imports\images\ and the like, snapshotFiles()), so a restore brings them back.

#include "nss/Text.h"

#include <chrono>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace nss
{
	struct FileWrite
	{
		std::filesystem::path path;      // absolute, or relative to the root's folder
		std::string text;                // UTF-8
		std::optional<TextFormat> format; // default: the existing file's, else defaultFormat()
	};

	struct CheckResult
	{
		bool ok = true;
		std::string message;
	};

	// Gets the root file to check (inside a temp copy for the validator).
	using Validator = std::function<CheckResult(const std::filesystem::path &root)>;

	struct SaveOptions
	{
		std::string reason = "save";
		Validator validator;   // before writing, on a temp copy
		Validator verify;      // after writing, on the real tree; failure rolls back
		bool snapshot = true;
		bool backup = true;    // <file>.bak
	};

	struct SaveResult
	{
		bool ok = false;
		std::string error;
		std::string snapshotId;
		std::vector<std::string> snapshotSkipped; // files the snapshot couldn't read (not .nss), not in it
		std::vector<std::filesystem::path> written;
		bool rolledBack = false;
		CheckResult check;     // what the validator or verifier said
	};

	struct SnapshotFile
	{
		std::string path;      // relative to the root's folder, '/' separated
		std::string sha256;
		uint64_t size = 0;
	};

	struct SnapshotInfo
	{
		std::string id;        // folder name, YYYYMMDD-HHMMSS[-n]
		std::filesystem::path dir;
		std::string reason;
		std::string created;   // ISO 8601 local time
		std::string root;      // root file name
		bool pinned = false;
		// "scope": "all" in the manifest: every file of snapshotFiles(), not only the
		// .nss ones (snapshots before 2.3.0-beta.6). Comparing with the current files
		// and restoring with removeExtra look at the same kind of files.
		bool allFiles = false;
		std::vector<std::string> skipped; // set by snapshot(): unreadable files left out (not saved in the manifest)
		std::vector<SnapshotFile> files;
	};

	// The limits on backups. Pinned snapshots are outside them.
	struct RetentionPolicy
	{
		size_t maxCount = 50;   // newest unpinned snapshots kept
		int maxAgeDays = 60;    // unpinned snapshots older than this go; < 0: no age limit
		std::optional<std::chrono::system_clock::time_point> now;  // for tests
	};

	// Where the user's limits come from (the app reads its preferences). Asked every
	// time they are needed, on whichever thread is saving.
	using RetentionSource = RetentionPolicy (*)();

	class ConfigStore
	{
	public:
		explicit ConfigStore(std::filesystem::path rootFile, std::filesystem::path backupsDir = {});

		const std::filesystem::path &rootFile() const { return _root; }
		std::filesystem::path rootDir() const { return _root.parent_path(); }
		const std::filesystem::path &backupsDir() const { return _backups; }

		SaveResult save(std::vector<FileWrite> writes, const SaveOptions &options = {});

		std::vector<std::filesystem::path> treeFiles() const;
		// What a snapshot keeps: treeFiles(), and every other file under the root's
		// folder except the backups, the backup-<time> folders `shell.exe
		// -config:reset` leaves, *.bak, *.tmp and *.log files. A file over
		// maxSnapshotFile, and the files past maxSnapshotOther in all (by path), are
		// left out; .nss files always count.
		std::vector<std::filesystem::path> snapshotFiles() const;
		static constexpr uint64_t maxSnapshotFile = 16ull << 20;
		static constexpr uint64_t maxSnapshotOther = 128ull << 20;
		std::optional<SnapshotInfo> snapshot(const std::string &reason, std::string *error = nullptr);
		std::vector<SnapshotInfo> snapshots() const;  // newest first
		std::optional<SnapshotInfo> findSnapshot(const std::string &id) const;
		bool pin(const std::string &id, bool pinned);
		// Puts the snapshot's files back (after taking a "before restore"
		// snapshot), byte for byte (images too). Files added since are left alone
		// unless removeExtra; then only those of the kind it kept (allFiles) go.
		bool restore(const std::string &id, std::string *error = nullptr, bool removeExtra = false);
		// Every store uses these limits, in save() and applyRetention(), so no caller
		// can prune with other ones. Without a source (nullptr): RetentionPolicy{}.
		static void setRetentionSource(RetentionSource source);
		static RetentionPolicy retention();
		// The snapshots of `list` (newest first, as snapshots() gives them) that are
		// outside the policy.
		static std::vector<SnapshotInfo> expired(const std::vector<SnapshotInfo> &list, const RetentionPolicy &policy);
		// Deletes snapshots outside the policy; returns how many.
		size_t applyRetention(const RetentionPolicy &policy);
		size_t applyRetention() { return applyRetention(retention()); }

		static bool atomicWrite(const std::filesystem::path &path, std::string_view bytes, std::string *error = nullptr);
		static std::string sha256(std::string_view bytes);

	private:
		std::filesystem::path absolute(const std::filesystem::path &p) const;
		std::string relative(const std::filesystem::path &p) const;

		std::filesystem::path _root;
		std::filesystem::path _backups;
	};

	// A Validator that runs `shell.exe -silent -config:check <root> -out:<tmp>`
	// without a window and passes when the JSON says "ok": true.
	Validator makeShellCheckValidator(std::filesystem::path shellExe, unsigned timeoutMs = 30000);
}
