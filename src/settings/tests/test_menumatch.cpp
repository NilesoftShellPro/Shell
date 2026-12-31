// The core's matching of Windows' item titles (src/dll/src/Include/MenuMatch.h),
// with titles as the screenshots of issue #39 show them (ru-RU, fr-FR, zh-CN).
// The accelerator letters are read off the underlines there; no translated
// Windows resources were available.

#include "doctest.h"

#include "../../dll/src/Include/MenuMatch.h"
// Shell's own string, the type the core hands to MenuMatch. It expects what
// shared/System.h declares before including it.
#include <windows.h>
#include <objbase.h>
EXTERN_C IMAGE_DOS_HEADER __ImageBase;
namespace { const auto CurrentModule = reinterpret_cast<HMODULE>(&__ImageBase); }
#pragma warning(push, 0)
#include "../../shared/System/Text/string.h"
#pragma warning(pop)

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace Match = Nilesoft::Shell::MenuMatch;
using Titles = std::vector<std::wstring_view>;

TEST_CASE("menu match: an East Asian accelerator is left aside")
{
    CHECK(Match::strip_accelerator(L"编辑(&E)") == L"编辑");
    CHECK(Match::strip_accelerator(L"打开方式(&H)") == L"打开方式");
    CHECK(Match::strip_accelerator(L"全部解压缩(&T)...") == L"全部解压缩...");
    CHECK(Match::strip_accelerator(L"以其他用户身份运行(&F)") == L"以其他用户身份运行");
    CHECK(Match::strip_accelerator(L"启用 BitLocker(&B)") == L"启用 BitLocker");
    CHECK(Match::strip_accelerator(L"预览(&V)") == Match::strip_accelerator(L"预览(&R)"));
    CHECK(Match::strip_accelerator(L"共享（&S）") == L"共享");
    CHECK(Match::strip_accelerator(L"固定到“开始”(&P)") == L"固定到“开始”");
}

TEST_CASE("menu match: titles without one are left as they are")
{
    for (const wchar_t *title : { L"", L"&Edit", L"Extract All...", L"Open (&O)", L"Copy (2)", L"(&A)",
                                  L"Отменить удаление", L"Уда&лить", L"&Удалить", L"Env&oyer vers",
                                  L"Exécuter en tant qu’autre utilisateur", L"预览", L"预览(V)",
                                  L"预览(&&)", L"新建(&N) 文件夹" }) {
        CHECK(Match::strip_accelerator(title).empty());
    }
}

TEST_CASE("menu match: the title as it is first, then without the accelerator")
{
    const std::set<std::wstring, std::less<>> known = { L"编辑", L"删除(&D)", L"&Edit" };
    std::vector<std::wstring> asked;
    auto lookup = [&](std::wstring_view t) -> const std::wstring * {
        asked.emplace_back(t);
        auto it = known.find(t);
        return it == known.end() ? nullptr : &*it;
    };

    CHECK(*Match::find(L"删除(&D)", lookup) == L"删除(&D)");
    CHECK(asked.size() == 1);
    CHECK(*Match::find(L"编辑(&E)", lookup) == L"编辑");

    asked.clear();
    CHECK(Match::find(L"Edit (&E)", lookup) == nullptr);
    CHECK(asked.size() == 1);
}

TEST_CASE("menu match: Undo and Redo by their shortcut")
{
    CHECK(Match::undo_redo_key(L"Ctrl+Z") == L'Z');
    CHECK(Match::undo_redo_key(L"CTRL+Z") == L'Z'); // Russian
    CHECK(Match::undo_redo_key(L"Ctrl+Y") == L'Y');
    CHECK(Match::undo_redo_key(L"Strg+Y") == L'Y');
    for (const wchar_t *keys : { L"", L"Ctrl+C", L"Alt+Z", L"Ctrl+Shift+Z", L"Ctrl+z", L"Enter" })
        CHECK(Match::undo_redo_key(keys) == 0);
}

TEST_CASE("menu match: of two items that read Delete, one is Delete")
{
    // Russian .msi: Uninstall, then Delete.
    CHECK(Match::same_command(Titles{ L"Уда&лить", L"&Удалить" }, L"&Удалить") ==
          std::vector<bool>{ false, true });
    CHECK(Match::same_command(Titles{ L"&Удалить", L"Уда&лить" }, L"&Удалить") ==
          std::vector<bool>{ true, false });
    // Neither as the resource has it: neither gets the id, both stay.
    CHECK(Match::same_command(Titles{ L"Уда&лить", L"Удали&ть" }, L"&Удалить") ==
          std::vector<bool>{ false, false });
    // Alone, or the same title twice: as before.
    CHECK(Match::same_command(Titles{ L"Уда&лить" }, L"&Удалить") == std::vector<bool>{ true });
    CHECK(Match::same_command(Titles{ L"Delete", L"Delete" }, L"&Delete") == std::vector<bool>{ true, true });
    CHECK(Match::same_command(Titles{ L"&Delete", L"&Delete" }, L"&Delete") == std::vector<bool>{ true, true });
}

TEST_CASE("menu match: empty titles and shortcuts, as the core's strings hold them")
{
    // An owner-drawn item has no title and most items no shortcut: c_str() is
    // null then, which crashed the engine when a view was built from it.
    const Nilesoft::Text::string none, cleared = L"";
    REQUIRE(none.c_str() == nullptr);
    REQUIRE(cleared.c_str() == nullptr);

    for (const auto *text : { &none, &cleared }) {
        CHECK(Match::view(*text).empty());
        CHECK(Match::view(*text).data() != nullptr);
        CHECK(Match::undo_redo_key(*text) == 0);
        CHECK(Match::strip_accelerator(*text).empty());

        int asked = 0;
        CHECK(Match::find(*text, [&](std::wstring_view t) -> const int * {
                  asked += t.empty();
                  return nullptr;
              }) == nullptr);
        CHECK(asked == 1);

        CHECK(Match::same_command(Titles{ Match::view(*text), L"&Delete" }, *text) ==
              std::vector<bool>{ true, false });
    }

    const Nilesoft::Text::string keys = L"Ctrl+Z", title = L"编辑(&E)";
    CHECK(Match::undo_redo_key(keys) == L'Z');
    CHECK(Match::strip_accelerator(title) == L"编辑");
}

TEST_CASE("menu match: Cancel of the drag-and-drop menu, whatever it reads as")
{
    constexpr uint32_t copy = 1001, move = 1002, link = 1003, undo = 2001, other = 3001;
    auto cancel = [](const std::vector<Match::Command> &commands) {
        return Match::drop_cancel(commands, { copy, move, link });
    };

    // Russian and French: Cancel read as Undo. Chinese: it matched nothing.
    CHECK(cancel({ { 2, move, L"Переместить" }, { 1, copy, L"Копировать" }, { 0, undo, L"Отменить" } }) == 2);
    CHECK(cancel({ { 1, copy, L"Copier ici" }, { 0, undo, L"Annuler" } }) == 1);
    CHECK(cancel({ { 3, link, L"在当前位置创建快捷方式(&S)" }, { 0, other, L"取消" } }) == 1);
    // An extension's commands in the same menu don't matter.
    CHECK(cancel({ { 2, move, L"Move here" }, { 87, other, L"Extract here" }, { 0, other, L"Cancel" } }) == 2);

    // Undo on the desktop or a folder's background: no "... here" command.
    CHECK(cancel({ { 28699, undo, L"Отменить" }, { 28931, other, L"Обновить" } }) == 2);
    CHECK(cancel({ { 0, undo, L"Annuler" } }) == 1);
    // In a drop menu only command 0 is Cancel, and only if it has a title.
    CHECK(cancel({ { 1, copy, L"Copy here" }, { 40, undo, L"Undo" } }) == 2);
    CHECK(cancel({ { 1, copy, L"Copy here" }, { 0, other, L"" } }) == 2);
    CHECK(cancel({}) == 0);
}

TEST_CASE("menu match: the other strings Play and Rotate are titled with")
{
    // The resource ids, read in this Windows' language: English only.
    if (PRIMARYLANGID(::GetUserDefaultUILanguage()) != LANG_ENGLISH)
        return;

    auto text = [](const wchar_t *path, uint32_t id) {
        wchar_t file[MAX_PATH]{}, value[128]{};
        ::ExpandEnvironmentStringsW(path, file, MAX_PATH);
        if (auto module = ::LoadLibraryExW(file, nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE)) {
            ::LoadStringW(module, id, value, ARRAYSIZE(value));
            ::FreeLibrary(module);
        }
        return std::wstring(value);
    };
    // Not every edition of Windows has these programs.
    auto check = [&](const wchar_t *path, uint32_t id, const wchar_t *english) {
        if (const auto value = text(path, id); !value.empty())
            CHECK(value == english);
    };

    namespace Id = Match::Resource;
    const auto viewer = L"%ProgramFiles%\\Windows Photo Viewer\\PhotoViewer.dll";
    check(viewer, Id::PhotoViewerRotateRight, L"Rotate righ&t");
    check(viewer, Id::PhotoViewerRotateLeft, L"Rotate &left");
    check(L"%SystemRoot%\\System32\\unregmp2.exe", Id::MediaPlayerPlay, L"&Play");
    check(L"%SystemRoot%\\System32\\windows.storage.dll", Id::DefaultPlay, L"P&lay");
}
