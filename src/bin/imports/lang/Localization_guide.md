# Nilesoft Shell Pro Localization Guide

This guide explains how to create, update, and verify context menu localization files. You can view and download these files from the GitHub repository (`https://github.com/NilesoftShellPro/Shell`) at `src/bin/imports/lang/*.nss`, or find them locally in your active configuration folder: **Nilesoft Shell Pro App → Home → Active config → Open folder → `imports/lang/*.nss`**.

> **Tip:** To create a new translation or update an existing one, it is recommended to download an existing file from GitHub as your template: open the desired file in `src/bin/imports/lang/*.nss` and click **Download raw file**. This guarantees you start with the correct encoding (**UTF-8 without BOM**) and line endings (**Unix `LF`**).

This guide is designed for both human translators and AI-assisted localization. If you use an AI model, make sure to choose a capable model with strong reasoning: simply attach this `.md` file and instruct the model to follow it as its specification/prompt.

---

## 1. Translator Requirements

To ensure your translation is accurate and feels native to Windows, two conditions are strongly recommended:

* **Windows 11 installed with the target display language** — the newer the build, the better. Most menu keys correspond directly to real Windows UI elements and should be verified live on the system.
* **Native speaker** — ideally, the translation should be written or reviewed by a native speaker of the target language to avoid literal translations and unnatural phrasing.

---

## 2. General Rules & Technical Requirements

* **Terminology Baseline & Casing:**
  * Use the official **Windows 11** UI as your baseline. Whenever a key maps to a real Windows UI element, your translation must match Microsoft's official string for the target language rather than being a free or literal translation from English.
  * Use **Sentence case** (only the first word and proper nouns are capitalized), **unless** the grammar of your target language requires otherwise (e.g., nouns in German) or the official Windows UI in your language capitalizes each word for that specific item (e.g., *All Control Panel Items* or *Network Connections* in English).
  * **Windows 10** terminology is retained **only for 6 legacy items** that no longer exist in Windows 11 (`status`, `cascade_windows`, `Show_windows_stacked`, `Show_windows_side_by_side`, `minimize_all_windows`, `restore_all_windows`).
* **Exact File Structure:**
  * Every language file must contain **strictly 105 keys and 125 lines**.
  * Preserve the exact section order, blank lines, comments (`// ...`), and exact key casing — including irregular key names (`Show_windows_stacked`, `Show_windows_side_by_side`, `taskbar_Settings`). Changing a key's casing will break the binding.
* **File Format:**
  * Encoding: **UTF-8 without BOM**.
  * Line endings: **Unix (`LF`)**, so `git diff` stays clean when submitting a Pull Request.
* **File Header & Attribution:**
  * The comment header at the top of the file must state the language name in the format `Language — Native Name` (for example: `Russian — Русский`, `Spanish (Spain) — Español (España)`, `Arabic — العربية`, `French (France) — Français (France)`, `Chinese (Simplified) — 中文 (简体)`).
  * Format the author line as `by: ...` — you can provide a profile link without `https://` (e.g., `github.com/author`), an email address, or a handle. When updating an existing translation, keep the original author and append yourself separated by a vertical bar: `by: author | author2`.
* **Escaping Ampersands (`&`):**
  * In native Win32 menus, a single `&` acts as a keyboard accelerator (underlining the next letter and hiding the `&`). Any literal ampersand in a menu label **must be doubled (`&&`)**. Example: for the official name "Network & internet", the English template uses `network="Network && internet"`.
* **Mnemonic `&` in `develop`:**
  * For Latin and Cyrillic scripts, keep the leading `&` access key (`&Develop`, `&Développer`, `&Разработка`).
  * For CJK languages (`zh-CN`, `zh-TW`, `ja`, `ko`), a single `&` before a character or Hangul syllable does not work due to IME input — either omit it (`开发`) or append a Latin letter in parentheses following Microsoft's convention (`开发(&D)`). For Arabic and other RTL languages, defer to the maintainer's preference.
* **Target Language Typography:**
  * Follow the official punctuation rules of your language (especially in strings containing colons: `datetime`, `guid`, `tip_run_as_admin`). For example, in French (`fr-FR`), standard typography (*Imprimerie nationale* and Microsoft's style guide) requires a space before `:`, `?`, and `!` (`Nom : GUID`), while Chinese (`zh-CN`, `zh-TW`) uses a full-width colon with no space (`名称：GUID`).
* **`@sel.count` Variable & Quoting:**
  * The `copy_multiple_paths` and `tools_copy_paths` strings **must be enclosed in single quotes `'...'`** so the NSS engine evaluates the `@sel.count` variable.
  * **Never** use an unescaped apostrophe `'` inside a single-quoted string — rephrase the sentence to avoid it.
  * `@sel.count` is only displayed when **2 or more items** are selected (always plural). You may place it inline or in parentheses at the end `(@sel.count)` if your language has complex pluralization or numeral declension rules.
* **Audit Rule ("Do No Harm"):**
  * When updating an existing translation, **only modify a string if you are 80%+ confident it is incorrect** (wrong Windows UI term, typo, outdated Windows 10 label, or mismatch with the template's meaning).
  * If you are unsure (especially when using AI), leave the existing string untouched and list it separately for a native speaker to review.

---

## 3. Key Type Legend

* **OS (Win11)** — verifiable directly in the Windows 11 UI (including built-in apps and command-line tools).
* **OS (Win10)** — verifiable in the Windows 10 UI (legacy features removed in Windows 11).
* **Do not translate** — real system folder name, brand, file format, or identifier; always keep identical to `en.nss`.
* **Custom** — a Nilesoft Shell-specific string; translate by meaning using the reference templates and native OS terminology.

---

## 4. Complete Reference for All 105 Keys

> **Verification tip:** Most commands below can be run via the **Run** dialog (`Win + R`) or **Command Prompt** (`Win + R` → `cmd` → Enter).

### Header & `// shell.nss` (2 keys)

| Key | Reference (`en.nss`) | Type | How to Verify & Translate |
| :--- | :--- | :--- | :--- |
| xxx | Welcome in english | Custom | Welcome/test string. Translate literally as "Welcome in [language name]" and always include the language name. Examples: `ru:Добро пожаловать на русском`, `fr-FR:Bienvenue en français`, `zh-CN:欢迎用中文`. |
| pin_unpin | Pin/Unpin | OS (Win11) | Two short verbs separated by `/` with no spaces ("Pin" and "Unpin"). **Where to check:** right-click any app in the Start menu or taskbar and check the verbs used in "Pin to taskbar" / "Unpin from taskbar". Examples: `ru:Закрепить/Открепить`, `fr-FR:Épingler/Désépingler`, `zh-CN:固定/取消固定`. |

### `// develop.nss` (3 keys)

| Key | Reference (`en.nss`) | Type | How to Verify & Translate |
| :--- | :--- | :--- | :--- |
| develop | &Develop | Custom | Submenu for developer tools (code editors, utilities). Keep the `&` mnemonic before an access letter in Latin/Cyrillic scripts; in CJK, omit `&` or use `(&D)`. Examples: `ru:&Разработка`, `fr-FR:&Développer`, `zh-CN:开发`. |
| editors | Editors | Custom | Submenu for text editors and IDEs (VS Code, Notepad++, Notepad, etc.). Examples: `ru:Редакторы`, `fr-FR:Éditeurs`, `zh-CN:编辑器`. |
| windows_notepad | Notepad | OS (Win11) | Official short name of the built-in Notepad app **without the `Windows` prefix** (for consistency with `Edge` and `Calculator`). **Where to check:** `Win + R` → `notepad` → check the window title or Start menu name. Examples: `ru:Блокнот`, `fr-FR:Bloc-notes`, `zh-CN:记事本`. |

### `// file-manage.nss` (25 keys)

| Key | Reference (`en.nss`) | Type | How to Verify & Translate |
| :--- | :--- | :--- | :--- |
| file_manage | File manage | Custom | Submenu for file operations (copying paths, changing extensions, attributes, etc.). This is an **action/process**, not an application: translate it as "File management" / "File manage", **not** as "File manager". Examples: `ru:Управление файлами`, `fr-FR:Gestion des fichiers`, `zh-CN:文件管理`. |
| copy_multiple_paths | 'Copy paths of @sel.count selected items' | Custom | **Must use single quotes `'...'`** (with no unescaped apostrophes inside). Detailed path-copying label shown when **2 or more** items are selected (always plural). Keep `@sel.count` **exactly as written** — Shell replaces it with the item count. You can place it inline or in parentheses at the end `(@sel.count)` if your language has complex plural/case rules. Make sure it clearly states that **paths** are being copied. Examples: `ru:'Скопировать пути выбранных объектов (@sel.count)'`, `fr-FR:'Copier les chemins des @sel.count éléments sélectionnés'`, `zh-CN:'复制选中的 @sel.count 个项目的路径'`. |
| all | Select all | OS (Win11) | **Selection triad (`all` / `invert` / `none`).** Do not translate these three keys literally as "All / Invert / None" — use the exact File Explorer commands. **Where to check:** open any folder in File Explorer (`Win + E`), click the **"See more" button (three dots `...`)** on the right side of the top toolbar, and check the three selection commands. Examples: `ru:Выделить все`, `fr-FR:Sélectionner tout`, `zh-CN:全部选择`. |
| invert | Invert selection | OS (Win11) | Second command in the same triad (File Explorer → **"See more" button (three dots `...`)** on the top toolbar). Examples: `ru:Обратить выделение`, `fr-FR:Inverser la sélection`, `zh-CN:反向选择`. |
| none | Select none | OS (Win11) | Third command in the same triad (File Explorer → **"See more" button (three dots `...`)** on the top toolbar). Use the official OS wording, even if Microsoft uses a shorter label in your language. Examples: `ru:Снять выделение`, `fr-FR:Aucun`, `zh-CN:全部取消`. |
| change_extension | Change extension | Custom | Command to rename the file extension of the selected file. Examples: `ru:Изменить расширение`, `fr-FR:Modifier l'extension`, `zh-CN:更改扩展名`. |
| take_ownership | Take ownership | Custom | Assigns the current user as the owner of the selected file or folder to grant full access permissions to protected system objects. You can check the terminology in `Win + R` → `cmd` → `takeown /?`; if no suitable short phrase appears there, translate it naturally by meaning. Examples: `ru:Стать владельцем`, `fr-FR:Prendre possession`, `zh-CN:获取所有权`. |
| show_hide | Show/Hide | OS (Win11) | Two verbs separated by `/` ("Show" and "Hide") for toggling hidden system items. **Where to check:** open File Explorer (`Win + E`), click **View** on the top toolbar (next to the **"See more" / three dots `...`** button), check the **Show** submenu name, and pair it with the standard antonym for "Hide". Examples: `ru:Показать/Скрыть`, `fr-FR:Afficher/Masquer`, `zh-CN:显示/隐藏`. |
| system_files | System files | Custom | Toggle for showing/hiding protected operating system files. Examples: `ru:Системные файлы`, `fr-FR:Fichiers système`, `zh-CN:系统文件`. |
| file_name_extensions | File name extensions | OS (Win11) | Toggle for displaying file extensions. **Where to check:** File Explorer (`Win + E`) → **View** (next to the "See more" / three dots button) → **Show** → exact label for file name extensions. Examples: `ru:Расширения имен файлов`, `fr-FR:Extensions de noms de fichiers`, `zh-CN:文件扩展名`. |
| attributes | Attributes | OS (Win11) | Submenu for file attributes (Hidden, System, Read-only, Archive). **Do not confuse with "Properties"!** **Where to check:** right-click any file → Properties (`Alt + Enter`) → General tab (bottom row), or the "Attributes" column in File Explorer Details view. Examples: `ru:Атрибуты`, `fr-FR:Attributs`, `zh-CN:属性`. |
| register_server | Server registration | Custom | Submenu title for `regsvr32` (registering and unregistering `.dll`/`.ocx` files). Use a **neutral noun** ("Server registration") rather than a verb ("Register server") so it does not contradict the `unregister` child item. Examples: `ru:Регистрация сервера`, `fr-FR:Inscription du serveur`, `zh-CN:服务器注册`. |
| register | Register | OS (Win11) | Action to register a COM server (`.dll`/`.ocx`). **Where to check:** run `Win + R` → `regsvr32 /?` and check the verb Microsoft uses for registering a server in the help dialog. Examples: `ru:Зарегистрировать`, `fr-FR:Inscrire`, `zh-CN:注册`. |
| unregister | Unregister | OS (Win11) | Action to unregister a COM server (`/u` flag in `regsvr32`). **Where to check:** in the same `Win + R` → `regsvr32 /?` dialog, check the description of `/u`. Examples: `ru:Отменить регистрацию`, `fr-FR:Annuler l'inscription`, `zh-CN:取消注册`. |
| attr_hidden | Hidden | OS (Win11) | "Hidden" file attribute. **Where to check:** file Properties (`Alt + Enter`) → General tab → Attributes, or `Win + R` → `cmd` → `attrib /?` (`H` flag). Examples: `ru:Скрытый`, `fr-FR:Caché`, `zh-CN:隐藏`. |
| attr_system | System | OS (Win11) | "System" file attribute (in many languages this is an adjective, distinct from the noun "System" in Settings). **Where to check:** `Win + R` → `cmd` → `attrib /?` → description of the `S` flag. Examples: `ru:Системный`, `fr-FR:Système`, `zh-CN:系统`. |
| attr_readonly | Read-only | OS (Win11) | "Read-only" file attribute. **Where to check:** file Properties (`Alt + Enter`) → General tab → Attributes, or `cmd` → `attrib /?` (`R` flag). Examples: `ru:Только чтение`, `fr-FR:Lecture seule`, `zh-CN:只读`. |
| attr_archive | Archive | OS (Win11) | Short name of the "Archive" attribute. **Do not** use the long sentence "File is ready for archiving" from the Advanced Attributes dialog! **Where to check:** `Win + R` → `cmd` → `attrib /?` → short name of the `A` flag. Examples: `ru:Архивный`, `fr-FR:Archive`, `zh-CN:存档`. |
| created | Created | OS (Win11) | File creation timestamp. **Where to check:** file Properties (`Alt + Enter`) → General tab. Examples: `ru:Создан`, `fr-FR:Créé le`, `zh-CN:创建时间`. |
| modified | Modified | OS (Win11) | File modification timestamp. **Where to check:** file Properties (`Alt + Enter`) → General tab. Examples: `ru:Изменен`, `fr-FR:Modifié le`, `zh-CN:修改时间`. |
| accessed | Accessed | OS (Win11) | File last-accessed timestamp. **Where to check:** file Properties (`Alt + Enter`) → General tab. Examples: `ru:Открыт`, `fr-FR:Dernier accès le`, `zh-CN:访问时间`. |
| new_folder | New folder | OS (Win11) | Creates a new folder (default name in File Explorer when pressing `Ctrl + Shift + N`). Follow Sentence case. Examples: `ru:Новая папка`, `fr-FR:Nouveau dossier`, `zh-CN:新建文件夹`. |
| new_file | New file | Custom | Creates a new file (keep wording and casing consistent with `tools_new_file`). Examples: `ru:Новый файл`, `fr-FR:Nouveau fichier`, `zh-CN:新建文件`. |
| datetime | Name: date and time | Custom | Item under `New folder`: creates a folder automatically named with the current date and time. Keep the "Name: ..." prefix using your language's punctuation rules so non-technical users aren't confused by raw "DateTime". Examples: `ru:Имя: дата и время`, `fr-FR:Nom : date et heure`, `zh-CN:名称：日期和时间`. |
| guid | Name: GUID | Custom | Item under `New folder`: creates a folder named with a GUID. Keep the "Name: ..." prefix and uppercase `GUID`. Examples: `ru:Имя: GUID`, `fr-FR:Nom : GUID`, `zh-CN:名称：GUID`. |

### `// goto.nss: Go to > Folder` (15 keys)

| Key | Reference (`en.nss`) | Type | How to Verify & Translate |
| :--- | :--- | :--- | :--- |
| goto_windows | Windows | Do not translate | Opens `C:\Windows` (`Win + R` → `%SystemRoot%`). System folder — do not translate. |
| goto_system | System32 | Do not translate | Opens `C:\Windows\System32` (`Win + R` → `%SystemRoot%\System32`). **Never translate as "System"!** |
| goto_program_files | Program Files | Do not translate | Opens `C:\Program Files` (`Win + R` → `%ProgramFiles%`). Do not translate. |
| goto_program_files_x86 | Program Files (x86) | Do not translate | Opens `C:\Program Files (x86)` (`Win + R` → `%ProgramFiles(x86)%`). Keep the parentheses around `(x86)`. |
| goto_programdata | ProgramData | Do not translate | Opens `C:\ProgramData` (`Win + R` → `%ProgramData%`). Do not translate. |
| goto_applications | Applications | Custom | Virtual folder of installed Windows applications (`shell:AppsFolder`). When opened via `Win + R` → `shell:AppsFolder`, File Explorer always displays the English name `Applications` in the title and address bar, and it cannot be navigated to manually. Simply translate the word `Applications` literally/naturally into your language. Examples: `ru:Приложения`, `fr-FR:Applications`, `zh-CN:应用程序`. |
| goto_users | Users | OS (Win11) | Display name of `C:\Users`. **Important:** opening `Win + R` → `C:\Users` will display the English name `Users` in the address bar and title. To see the official localized name, open File Explorer (`Win + E`) and **manually** navigate to drive `C:` — the folder will appear in your system language. Examples: `ru:Пользователи`, `fr-FR:Utilisateurs`, `zh-CN:用户`. |
| goto_desktop | Desktop | OS (Win11) | **Where to check:** `Win + R` → `shell:Desktop` (or open File Explorer manually) → folder name in the address bar. Examples: `ru:Рабочий стол`, `fr-FR:Bureau`, `zh-CN:桌面`. |
| goto_downloads | Downloads | OS (Win11) | **Where to check:** `Win + R` → `shell:Downloads` (or open File Explorer manually) → folder name in the address bar. Examples: `ru:Загрузки`, `fr-FR:Téléchargements`, `zh-CN:下载`. |
| goto_pictures | Pictures | OS (Win11) | **Where to check:** `Win + R` → `shell:My Pictures` (or open File Explorer manually) → folder name in the address bar. Examples: `ru:Изображения`, `fr-FR:Images`, `zh-CN:图片`. |
| goto_documents | Documents | OS (Win11) | **Where to check:** `Win + R` → `shell:Personal` (or open File Explorer manually) → folder name in the address bar. Examples: `ru:Документы`, `fr-FR:Documents`, `zh-CN:文档`. |
| goto_startmenu | Start menu | OS (Win11) | **Where to check:** `Win + R` → `shell:Common Start Menu` (or `shell:Start Menu`) → folder name in the File Explorer address bar. Examples: `ru:Главное меню`, `fr-FR:Menu Démarrer`, `zh-CN:「开始」菜单`. |
| goto_profile | Profile | Custom | Opens the current user's home folder (`Win + R` → `%USERPROFILE%`). Translate as "Profile" (or "Personal folder" if that is more natural in your language). Examples: `ru:Профиль`, `fr-FR:Profil`, `zh-CN:个人文件夹`. |
| goto_appdata | AppData | Do not translate | Opens `AppData` (`Win + R` → `%AppData%\..`). System folder — do not translate. |
| goto_temp | Temp | Do not translate | Opens the temporary folder (`Win + R` → `%Temp%`). Do not translate. |

### `// goto.nss` (27 keys)

| Key | Reference (`en.nss`) | Type | How to Verify & Translate |
| :--- | :--- | :--- | :--- |
| folder | Folder | OS (Win11) | "Folder" submenu — strictly **singular**. **Where to check:** right-click the desktop → New → first item ("Folder"). Examples: `ru:Папка`, `fr-FR:Dossier`, `zh-CN:文件夹`. |
| all_control_panel_items | All Control Panel Items | OS (Win11) | **Where to check:** `Win + R` → `shell:ControlPanelFolder` (or `control` → switch view to "Small icons") → check the text in the address bar. Examples: `ru:Все элементы панели управления`, `fr-FR:Tous les Panneaux de configuration`, `zh-CN:所有控制面板项`. |
| system | System | OS (Win11) | Top-level "System" section in Settings. **Do not confuse** with "Home" or with the file attribute adjective `attr_system`! **Where to check:** `Win + R` → `ms-settings:system` → page heading and left sidebar item. Examples: `ru:Система`, `fr-FR:Système`, `zh-CN:系统`. |
| about | About | OS (Win11) | "About" subsection in Settings. **Where to check:** `Win + R` → `ms-settings:about` → page heading. Examples: `ru:О системе`, `fr-FR:Informations système`, `zh-CN:系统信息`. |
| your_info | Your info | OS (Win11) | Account info subsection. **Where to check:** `Win + R` → `ms-settings:yourinfo` → page heading. Examples: `ru:Ваши данные`, `fr-FR:Vos informations`, `zh-CN:你的信息`. |
| system_info | System information (CMD) | Custom | Runs `cmd /K systeminfo`. Always append `(CMD)` at the end so users can distinguish it from the Settings `about` page (especially in languages like `fr-FR` and `zh-CN` where `about` and "System information" use the same phrase). Examples: `ru:Сведения о конфигурации (CMD)`, `fr-FR:Informations système (CMD)`, `zh-CN:系统信息 (CMD)`. |
| search | Search | OS (Win11) | Launches File Explorer search (`search-ms:`). This is not a Settings page — simply use the official word "Search" from the Windows taskbar search box or File Explorer. Examples: `ru:Поиск`, `fr-FR:Rechercher`, `zh-CN:搜索`. |
| usb | USB | Do not translate | USB subsection (`Win + R` → `ms-settings:usb`). Always `USB`. |
| windows_update | Windows Update | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:windowsupdate` → top-level item in the left sidebar. In some languages Microsoft keeps it untranslated; in others it is localized. Examples: `ru:Центр обновления Windows`, `fr-FR:Windows Update`, `zh-CN:Windows 更新`. |
| windows_defender | Windows Security | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:windowsdefender` → section name. Use the current Windows 11 name, not the outdated "Windows Defender". Examples: `ru:Безопасность Windows`, `fr-FR:Sécurité Windows`, `zh-CN:Windows 安全中心`. |
| apps | Apps | OS (Win11) | Top-level "Apps" section in Settings. **Where to check:** `Win + R` → `ms-settings:appsfeatures` → parent section name in the left sidebar. Examples: `ru:Приложения`, `fr-FR:Applications`, `zh-CN:应用`. |
| apps_features | Installed apps | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:appsfeatures` → page heading. Renamed in Windows 11 (do not use the old Windows 10 label "Apps & features"). Examples: `ru:Установленные приложения`, `fr-FR:Applications installées`, `zh-CN:安装的应用`. |
| default_apps | Default apps | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:defaultapps` → page heading. Examples: `ru:Приложения по умолчанию`, `fr-FR:Applications par défaut`, `zh-CN:默认应用`. |
| optional_features | Optional features | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:optionalfeatures` → page heading. Examples: `ru:Дополнительные компоненты`, `fr-FR:Fonctionnalités facultatives`, `zh-CN:可选功能`. |
| startup | Startup | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:startupapps` → page heading. Examples: `ru:Автозагрузка`, `fr-FR:Démarrage`, `zh-CN:启动`. |
| personalization | Personalization | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:personalization` → page heading. Examples: `ru:Персонализация`, `fr-FR:Personnalisation`, `zh-CN:个性化`. |
| lockscreen | Lock screen | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:lockscreen` → page heading. Examples: `ru:Экран блокировки`, `fr-FR:Écran de verrouillage`, `zh-CN:锁屏界面`. |
| background | Background | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:personalization-background` → page heading. Examples: `ru:Фон`, `fr-FR:Arrière-plan`, `zh-CN:背景`. |
| colors | Colors | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:colors` → page heading. Examples: `ru:Цвета`, `fr-FR:Couleurs`, `zh-CN:颜色`. |
| themes | Themes | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:themes` → page heading. Examples: `ru:Темы`, `fr-FR:Thèmes`, `zh-CN:主题`. |
| start | Start | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:personalization-start` → page heading. Examples: `ru:Пуск`, `fr-FR:Démarrer`, `zh-CN:开始`. |
| taskbar | Taskbar | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:taskbar` → page heading. Examples: `ru:Панель задач`, `fr-FR:Barre des tâches`, `zh-CN:任务栏`. |
| network | Network && internet | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:network` → page heading. If the localized Windows name contains an ampersand `&`, **you must double it (`&&`)**! Examples: `ru:Сеть и Интернет`, `fr-FR:Réseau et Internet`, `zh-CN:网络和 Internet`. |
| status | Status | OS (Win10) | **Windows 10 only:** "Status" subsection under Settings → Network & Internet (`ms-settings:network-status`). If you don't have Windows 10, look up the official term online or ask an AI; as a last resort, translate it naturally yourself. Examples: `ru:Состояние`, `fr-FR:État`, `zh-CN:状态`. |
| ethernet | Ethernet | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:network-ethernet` → section name. Verify on the OS: most languages keep `Ethernet`, while some localize it. Examples: `ru:Ethernet`, `fr-FR:Ethernet`, `zh-CN:以太网`. |
| wifi | Wi-Fi | OS (Win11) | **Where to check:** `Win + R` → `ms-settings:network-wifi` → section name. Most languages use `Wi-Fi`, while some locales officially use `WLAN`. Examples: `ru:Wi-Fi`, `fr-FR:Wi-Fi`, `zh-CN:WLAN`. |
| connections | Network Connections | OS (Win11) | **Where to check:** `Win + R` → `ncpa.cpl` → exact title of the Control Panel window that opens. Examples: `ru:Сетевые подключения`, `fr-FR:Connexions réseau`, `zh-CN:网络连接`. |

### `// terminal.nss` (1 key)

| Key | Reference (`en.nss`) | Type | How to Verify & Translate |
| :--- | :--- | :--- | :--- |
| tip_run_as_admin | this.title + ": hold SHIFT or RIGHT-CLICK to run as administrator" | Custom + OS | Tooltip shown when hovering over terminal items. **Always keep the expression format `this.title + ": ..."`** — `this.title` inserts the specific terminal's name. Follow your language's punctuation rules before the colon (` : ` in French, `：` in Chinese). Capitalize the localized equivalents of `SHIFT` and `RIGHT-CLICK` for visual emphasis, and match the exact Windows context menu wording for "run as administrator" (right-click any `.exe` file to check). Examples: `ru:this.title + ": удерживайте SHIFT или нажмите ПКМ для запуска от имени администратора"`, `fr-FR:this.title + " : maintenez MAJ ou faites un CLIC DROIT pour exécuter en tant qu'administrateur"`, `zh-CN:this.title + "：按住 SHIFT 或右键单击，以管理员身份运行"`. |

### `// taskbar.nss` (12 keys)

| Key | Reference (`en.nss`) | Type | How to Verify & Translate |
| :--- | :--- | :--- | :--- |
| win_apps | Apps | OS (Win11) | Apps submenu in the taskbar context menu. Matches the value of `apps`. Examples: `ru:Приложения`, `fr-FR:Applications`, `zh-CN:应用`. |
| paint | Paint | OS (Win11) | **Where to check:** `Win + R` → `mspaint` → app name in the window title or Start menu. Most languages keep `Paint`, while CJK and some others localize it. Examples: `ru:Paint`, `fr-FR:Paint`, `zh-CN:画图`. |
| edge | Edge | Do not translate | Short name of Microsoft Edge without the `Microsoft` prefix. |
| calculator | Calculator | OS (Win11) | Official short name of the built-in Calculator app **without the `Windows` prefix**. **Where to check:** `Win + R` → `calc` → window title. Examples: `ru:Калькулятор`, `fr-FR:Calculatrice`, `zh-CN:计算器`. |
| windows | Windows | OS (Win10) | **Plural of "window"** (submenu for managing open windows), **not the Windows OS name!** Examples: `ru:Окна`, `fr-FR:Fenêtres`, `zh-CN:窗口`. |
| cascade_windows | Cascade windows | OS (Win10) | **Windows 10 only:** right-click an empty area of the taskbar → Cascade windows. If you don't have Windows 10, look up the official term online or ask an AI; as a last resort, translate it naturally yourself. Examples: `ru:Расположить окна каскадом`, `fr-FR:Fenêtres en cascade`, `zh-CN:层叠窗口`. |
| Show_windows_stacked | Show windows stacked | OS (Win10) | **Windows 10 only:** right-click the taskbar → Show windows stacked. **Keep the capital `S` in the key name.** If you don't have Windows 10, look up the official term online or ask an AI; as a last resort, translate it naturally yourself. Examples: `ru:Расположить окна стопкой`, `fr-FR:Afficher les fenêtres empilées`, `zh-CN:堆叠显示窗口`. |
| Show_windows_side_by_side | Show windows side by side | OS (Win10) | **Windows 10 only:** right-click the taskbar → Show windows side by side. **Keep the capital `S` in the key name.** If you don't have Windows 10, look up the official term online or ask an AI; as a last resort, translate it naturally yourself. Examples: `ru:Расположить окна рядом`, `fr-FR:Afficher les fenêtres côte à côte`, `zh-CN:并排显示窗口`. |
| minimize_all_windows | Minimize all windows | OS (Win10) | **Windows 10 only:** command to minimize all open windows (paired with `restore_all_windows`). If you don't have Windows 10, look up the official term online or ask an AI; as a last resort, translate it naturally yourself. Examples: `ru:Свернуть все окна`, `fr-FR:Réduire toutes les fenêtres`, `zh-CN:最小化所有窗口`. |
| restore_all_windows | Restore all windows | OS (Win10) | **Windows 10 only:** command to restore all minimized windows. If you don't have Windows 10, look up the official term online or ask an AI; as a last resort, translate it naturally yourself. Examples: `ru:Восстановить все окна`, `fr-FR:Restaurer toutes les fenêtres`, `zh-CN:还原所有窗口`. |
| task_manager | Task Manager | OS (Win11) | **Where to check:** right-click the Windows 11 taskbar, or run `Win + R` → `taskmgr` (or `Ctrl + Shift + Esc`) → window title. Examples: `ru:Диспетчер задач`, `fr-FR:Gestionnaire des tâches`, `zh-CN:任务管理器`. |
| taskbar_Settings | Taskbar settings | OS (Win11) | **Where to check:** right-click an empty area of the Windows 11 taskbar → second item. **Keep the capital `S` in the key name.** Examples: `ru:Параметры панели задач`, `fr-FR:Paramètres de la barre des tâches`, `zh-CN:任务栏设置`. |

### `// my-tools.nss` (20 keys)

| Key | Reference (`en.nss`) | Type | How to Verify & Translate |
| :--- | :--- | :--- | :--- |
| tools_copy | Copy | OS (Win11) | Standard copy command. **Where to check:** right-click any file or selected text in File Explorer. Examples: `ru:Копировать`, `fr-FR:Copier`, `zh-CN:复制`. |
| tools_copy_paths | 'Copy @sel.count paths' | Custom | **Must use single quotes `'...'`** (with no unescaped apostrophes inside). Compact version of `copy_multiple_paths` for the tools submenu (must remain noticeably shorter than the long form; `@sel.count` is always 2+ items). Examples: `ru:'Копировать пути (@sel.count)'`, `fr-FR:'Copier les chemins (@sel.count)'`, `zh-CN:'复制 @sel.count 个路径'`. |
| tools_new_file | New file | Custom | Creates a new file (must match `new_file`). Examples: `ru:Новый файл`, `fr-FR:Nouveau fichier`, `zh-CN:新建文件`. |
| tools_new_txt | Text file (.txt) | Custom | Translate only "Text file" and keep `(.txt)` as-is. Examples: `ru:Текстовый файл (.txt)`, `fr-FR:Fichier texte (.txt)`, `zh-CN:文本文件 (.txt)`. |
| tools_new_md | Markdown (.md) | Do not translate | Format name and extension are not translated. |
| tools_new_py | Python (.py) | Do not translate | Language name and extension are not translated. |
| tools_system | System | Custom | Submenu for system utilities (Restart Explorer, power actions, etc.). Use the same noun as in `system`. Examples: `ru:Система`, `fr-FR:Système`, `zh-CN:系统`. |
| tools_restart_explorer | Restart Explorer | OS (Win11) | Restarts `explorer.exe`. **Where to check:** open Task Manager (`Ctrl + Shift + Esc`) → find the "Windows Explorer" process, right-click it, and check the exact verb for "Restart" + the official localized name of File Explorer. Examples: `ru:Перезапустить Проводник`, `fr-FR:Redémarrer l'Explorateur`, `zh-CN:重启文件资源管理器`. |
| tools_empty_recycle_bin | Empty Recycle Bin | OS (Win11) | **Where to check:** right-click the Recycle Bin icon on the desktop (or run `Win + R` → `shell:RecycleBinFolder` → toolbar button). Examples: `ru:Очистить корзину`, `fr-FR:Vider la Corbeille`, `zh-CN:清空回收站`. |
| tools_flush_dns | Flush DNS | Custom | Runs `ipconfig /flushdns`. Translate using a natural technical phrase in your language (e.g., "Clear/Flush DNS cache"). Examples: `ru:Очистить кэш DNS`, `fr-FR:Vider le cache DNS`, `zh-CN:刷新 DNS 缓存`. |
| tools_god_mode | God Mode | Do not translate | Well-known name of the hidden Windows master control folder (`GodMode.{ED7BA470-...}`). Keep as `God Mode`. |
| tools_lock | Lock | OS (Win11) | **Where to check:** Start menu → click your profile picture (or press `Ctrl + Alt + Del`) → Lock option. Examples: `ru:Блокировка`, `fr-FR:Verrouiller`, `zh-CN:锁定`. |
| tools_sleep | Sleep | OS (Win11) | **Where to check:** Start menu → Power button → Sleep. Examples: `ru:Спящий режим`, `fr-FR:Mettre en veille`, `zh-CN:睡眠`. |
| tools_sign_out | Sign out | OS (Win11) | **Where to check:** Start menu → profile picture (or `Ctrl + Alt + Del`, or `Win + X` → "Shut down or sign out"). Examples: `ru:Выйти`, `fr-FR:Se déconnecter`, `zh-CN:注销`. |
| tools_restart | Restart | OS (Win11) | **Where to check:** Start menu → Power button → Restart. Examples: `ru:Перезагрузка`, `fr-FR:Redémarrer`, `zh-CN:重启`. |
| tools_shut_down | Shut down | OS (Win11) | **Where to check:** Start menu → Power button → Shut down. Examples: `ru:Завершение работы`, `fr-FR:Arrêter`, `zh-CN:关机`. |
| tools_confirm_empty_recycle_bin | Permanently delete everything in the Recycle Bin? | Custom | Confirmation prompt before emptying the Recycle Bin. Use your language's official name for "Recycle Bin" and keep the emphasis on permanent deletion. Examples: `ru:Безвозвратно удалить все содержимое корзины?`, `fr-FR:Supprimer définitivement tout le contenu de la Corbeille ?`, `zh-CN:要永久删除回收站中的所有项目吗？`. |
| tools_confirm_sign_out | Sign out now? Unsaved work will be lost. | Custom | Confirmation prompt before signing out, warning about unsaved work. Examples: `ru:Выйти из системы сейчас? Несохраненные данные будут потеряны.`, `fr-FR:Se déconnecter maintenant ? Tout travail non enregistré sera perdu.`, `zh-CN:现在注销吗？未保存的工作将会丢失。`. |
| tools_confirm_restart | Restart the computer now? Unsaved work will be lost. | Custom | Confirmation prompt before restarting the PC, warning about unsaved work. Examples: `ru:Перезагрузить компьютер сейчас? Несохраненные данные будут потеряны.`, `fr-FR:Redémarrer l'ordinateur maintenant ? Tout travail non enregistré sera perdu.`, `zh-CN:现在重启计算机吗？未保存的工作将会丢失。`. |
| tools_confirm_shut_down | Shut down the computer now? Unsaved work will be lost. | Custom | Confirmation prompt before shutting down the PC, warning about unsaved work. Examples: `ru:Выключить компьютер сейчас? Несохраненные данные будут потеряны.`, `fr-FR:Arrêter l'ordinateur maintenant ? Tout travail non enregistré sera perdu.`, `zh-CN:现在关闭计算机吗？未保存的工作将会丢失。`. |

---

## 5. Reference Template (`en.nss`)

Use this file as the structural baseline (strictly 105 keys / 125 lines):

```nss
/*
English
by: github.com/moudey
*/

xxx="Welcome in english"
// shell.nss
pin_unpin="Pin/Unpin"

// develop.nss
develop="&Develop"
editors="Editors"
windows_notepad="Notepad"

// file-manage.nss
file_manage="File manage"
copy_multiple_paths='Copy paths of @sel.count selected items'
all="Select all"
invert="Invert selection"
none="Select none"
change_extension="Change extension"
take_ownership="Take ownership"
show_hide="Show/Hide"
system_files="System files"
file_name_extensions="File name extensions"
attributes="Attributes"
register_server="Server registration"
register="Register"
unregister="Unregister"
attr_hidden="Hidden"
attr_system="System"
attr_readonly="Read-only"
attr_archive="Archive"
created="Created"
modified="Modified"
accessed="Accessed"
new_folder="New folder"
new_file="New file"
datetime="Name: date and time"
guid="Name: GUID"

// goto.nss: Go to > Folder
goto_windows="Windows"
goto_system="System32"
goto_program_files="Program Files"
goto_program_files_x86="Program Files (x86)"
goto_programdata="ProgramData"
goto_applications="Applications"
goto_users="Users"
goto_desktop="Desktop"
goto_downloads="Downloads"
goto_pictures="Pictures"
goto_documents="Documents"
goto_startmenu="Start menu"
goto_profile="Profile"
goto_appdata="AppData"
goto_temp="Temp"

// goto.nss
folder="Folder"
all_control_panel_items="All Control Panel Items"
system="System"
about="About"
your_info="Your info"
system_info="System information (CMD)"
search="Search"
usb="USB"
windows_update="Windows Update"
windows_defender="Windows Security"
apps="Apps"
apps_features="Installed apps"
default_apps="Default apps"
optional_features="Optional features"
startup="Startup"
personalization="Personalization"
lockscreen="Lock screen"
background="Background"
colors="Colors"
themes="Themes"
start="Start"
taskbar="Taskbar"
network="Network && internet"
status="Status"
ethernet="Ethernet"
wifi="Wi-Fi"
connections="Network Connections"

// terminal.nss
tip_run_as_admin=this.title + ": hold SHIFT or RIGHT-CLICK to run as administrator"

// taskbar.nss
win_apps="Apps"
paint="Paint"
edge="Edge"
calculator="Calculator"
windows="Windows"
cascade_windows="Cascade windows"
Show_windows_stacked="Show windows stacked"
Show_windows_side_by_side="Show windows side by side"
minimize_all_windows="Minimize all windows"
restore_all_windows="Restore all windows"
task_manager="Task Manager"
taskbar_Settings="Taskbar settings"

// my-tools.nss
tools_copy="Copy"
tools_copy_paths='Copy @sel.count paths'
tools_new_file="New file"
tools_new_txt="Text file (.txt)"
tools_new_md="Markdown (.md)"
tools_new_py="Python (.py)"
tools_system="System"
tools_restart_explorer="Restart Explorer"
tools_empty_recycle_bin="Empty Recycle Bin"
tools_flush_dns="Flush DNS"
tools_god_mode="God Mode"
tools_lock="Lock"
tools_sleep="Sleep"
tools_sign_out="Sign out"
tools_restart="Restart"
tools_shut_down="Shut down"
tools_confirm_empty_recycle_bin="Permanently delete everything in the Recycle Bin?"
tools_confirm_sign_out="Sign out now? Unsaved work will be lost."
tools_confirm_restart="Restart the computer now? Unsaved work will be lost."
tools_confirm_shut_down="Shut down the computer now? Unsaved work will be lost."
```