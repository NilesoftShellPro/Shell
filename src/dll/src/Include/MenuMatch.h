#pragma once

// Telling Windows' own menu items apart by their titles, where the title as it
// stands isn't enough (issue #39). Standard library only, so settings_tests
// can include it.

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace Nilesoft::Shell::MenuMatch
{
	// Strings Windows titles a command with that need not read like shell32's
	// outside English. Play and Lecture are both "Play" in French, and Chinese
	// words Photo Viewer's rotate commands in its own way.
	namespace Resource
	{
		constexpr uint32_t PhotoViewerRotateRight = 3050;	// PhotoViewer.dll
		constexpr uint32_t PhotoViewerRotateLeft = 3051;
		constexpr uint32_t MediaPlayerPlay = 9991;			// unregmp2.exe, Media Player's play verb
		constexpr uint32_t DefaultPlay = 8498;				// windows.storage.dll, a play verb with no text
	}

	// Shell's own string, as text. Its c_str() is null when it is empty (an
	// owner-drawn item's title, an item with no shortcut), which a
	// std::wstring_view must not be built from. Never pass c_str() to the
	// functions here: pass the string, or this.
	template<typename String>
	std::wstring_view view(const String &text)
	{
		const wchar_t *data = text.c_str();
		return data ? std::wstring_view(data, text.length()) : std::wstring_view(L"", 0);
	}

	// East Asian Windows writes an accelerator after the title, "编辑(&E)", and
	// the letter need not be the same in the menu and in the resource it is
	// matched with. Returns the title without it (a trailing "..." stays), or ""
	// when there is none. Only for titles with East Asian text, so that an
	// English "Name (&X)" is matched as before.
	inline std::wstring strip_accelerator(std::wstring_view title)
	{
		size_t end = title.size();
		while(end > 0 && (title[end - 1] == L'.' || title[end - 1] == L'\u2026' || title[end - 1] == L' '))
			end--;

		if(end < 4)
			return {};

		const wchar_t open = title[end - 4], key = title[end - 2], close = title[end - 1];
		if((open != L'(' && open != L'\uFF08') || title[end - 3] != L'&' || (close != L')' && close != L'\uFF09'))
			return {};

		if(!((key >= L'A' && key <= L'Z') || (key >= L'a' && key <= L'z') || (key >= L'0' && key <= L'9')))
			return {};

		size_t head = end - 4;
		while(head > 0 && title[head - 1] == L' ')
			head--;

		for(size_t i = 0; i < head; i++)
		{
			if(title[i] >= 0x2E80)
				return std::wstring(title.substr(0, head)).append(title.substr(end));
		}
		return {};
	}

	template<typename String, typename = decltype(std::declval<const String &>().c_str())>
	std::wstring strip_accelerator(const String &title)
	{
		return strip_accelerator(view(title));
	}

	// lookup(title) for the title as it is, then without its accelerator.
	template<typename Lookup>
	auto find(std::wstring_view title, Lookup lookup) -> decltype(lookup(title))
	{
		if(auto found = lookup(title))
			return found;

		if(const auto plain = strip_accelerator(title); !plain.empty())
			return lookup(std::wstring_view(plain));

		return {};
	}

	template<typename String, typename Lookup, typename = decltype(std::declval<const String &>().c_str())>
	auto find(const String &title, Lookup lookup)
	{
		return find(view(title), lookup);
	}

	// L'Z' for the shortcut of Undo (Ctrl+Z), L'Y' for that of Redo (Ctrl+Y),
	// otherwise 0. Their titles name the action ("Undo Delete"), so no one
	// resource string is the whole title. German Windows writes Strg.
	inline wchar_t undo_redo_key(std::wstring_view keys)
	{
		if(keys.size() != 6 || keys[4] != L'+')
			return 0;

		auto is = [keys](const wchar_t *lower)
		{
			for(size_t i = 0; i < 4; i++)
			{
				if((keys[i] | 0x20) != lower[i])
					return false;
			}
			return true;
		};

		if(!is(L"ctrl") && !is(L"strg"))
			return 0;

		return keys[5] == L'Z' || keys[5] == L'Y' ? keys[5] : 0;
	}

	template<typename String, typename = decltype(std::declval<const String &>().c_str())>
	wchar_t undo_redo_key(const String &keys)
	{
		return undo_redo_key(view(keys));
	}

	// One command of a menu: its command id, the id its title gave it, and the
	// title.
	struct Command
	{
		uint32_t wid{};
		uint32_t uid{};
		std::wstring_view title;
	};

	// Cancel in the menu of a right-button drag-and-drop. Its title doesn't say
	// enough: Russian and French Windows use one word for Cancel and Undo. That
	// menu is the one with a "... here" command (drop_ids), and Cancel is its
	// command 0, which dismissing the menu returns. Returns its index, or
	// commands.size() when this isn't such a menu.
	inline size_t drop_cancel(const std::vector<Command> &commands, std::initializer_list<uint32_t> drop_ids)
	{
		bool drop = false;
		size_t cancel = commands.size();
		for(size_t i = 0; i < commands.size(); i++)
		{
			for(auto id : drop_ids)
				drop |= commands[i].uid == id;

			if(commands[i].wid == 0 && !commands[i].title.empty())
				cancel = i;
		}
		return drop ? cancel : commands.size();
	}

	// Items of one menu whose titles all read as the same Windows command, though
	// they need not be it: Russian Windows calls both Delete and an installer's
	// Uninstall "Удалить". Which of them are the command, going by the title as
	// its resource has it, '&' included: the one written exactly so. When none
	// is and they differ, none can be told to be it.
	inline std::vector<bool> same_command(const std::vector<std::wstring_view> &titles, std::wstring_view resource)
	{
		std::vector<bool> is(titles.size(), true);
		if(titles.size() < 2)
			return is;

		bool exact = false, differ = false;
		for(auto title : titles)
		{
			exact |= title == resource;
			differ |= title != titles.front();
		}

		if(exact || differ)
		{
			for(size_t i = 0; i < titles.size(); i++)
				is[i] = titles[i] == resource;
		}
		return is;
	}

	template<typename String, typename = decltype(std::declval<const String &>().c_str())>
	std::vector<bool> same_command(const std::vector<std::wstring_view> &titles, const String &resource)
	{
		return same_command(titles, view(resource));
	}
}
