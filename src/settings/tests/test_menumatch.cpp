// The core's matching of Windows' item titles (src/dll/src/Include/MenuMatch.h),
// with titles as the screenshots of issue #39 show them (ru-RU, fr-FR, zh-CN).
// The accelerator letters are read off the underlines there; no translated
// Windows resources were available.

#include "doctest.h"

#include "../../dll/src/Include/MenuMatch.h"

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
