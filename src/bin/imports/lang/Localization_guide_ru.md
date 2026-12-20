# Руководство по локализации Nilesoft Shell Pro

Это руководство описывает правила создания, обновления и проверки языковых файлов контекстного меню. Вы можете скачать и просмотреть эти файлы в репозитории проекта на GitHub (`https://github.com/NilesoftShellPro/Shell`) по пути `src/bin/imports/lang/*.nss`, либо найти их локально в папке активной конфигурации: **Nilesoft Shell Pro App → Home → Active config → Open folder → `imports/lang/*.nss`**.

> **Совет:** Чтобы создать новый перевод или обновить существующий, рекомендуется скачать нужный файл с GitHub в качестве шаблона: откройте файл по пути `src/bin/imports/lang/*.nss` и нажмите **Download raw file**. Так вы сразу получите заготовку с правильной кодировкой (**UTF-8 без BOM**) и форматом переносов строк (**Unix `LF`**).

Это руководство подходит как для переводчиков-людей, так и в качестве спецификации для перевода с помощью ИИ. Если вы используете ИИ, убедитесь, что выбрали достаточно сильную модель с хорошим уровнем рассуждений: просто приложите этот `.md`-файл и укажите его в качестве основной инструкции (промпта).

---

## 1. Требования к переводчику

Чтобы перевод был точным и соответствовал родному интерфейсу Windows, рекомендуется соблюдать два условия:

* **Установленная Windows 11 с целевым языком интерфейса** — чем свежее сборка, тем лучше. Большинство ключей в меню соответствуют реальным элементам ОС, и их нужно проверять напрямую в системе.
* **Носитель языка** — желательно, чтобы перевод выполнял или финально вычитывал носитель целевого языка, чтобы избежать буквальных калек и неестественных формулировок.

---

## 2. Общие правила и технические требования

* **База терминологии и регистр:**
  * Ориентир — официальный интерфейс **Windows 11**. Если ключ соответствует реальному элементу интерфейса Windows, перевод обязан точно повторять официальную строку Microsoft для целевого языка, а не быть вольным или буквальным переводом с английского.
  * Используется **Sentence case** (с заглавной буквы пишется только первое слово и имена собственные, а не каждое слово), **кроме случаев**, когда правила целевого языка требуют иного (например, существительные в немецком) или конкретное название в официальном UI Windows на вашем языке пишется с заглавной для каждого слова (например, *All Control Panel Items* / *Network Connections* в английском).
  * Терминология **Windows 10** сохраняется **только для 6 legacy-пунктов**, которых больше нет в Windows 11 (`status`, `cascade_windows`, `Show_windows_stacked`, `Show_windows_side_by_side`, `minimize_all_windows`, `restore_all_windows`).
* **Точная структура файла:**
  * Каждый языковой файл должен содержать **строго 105 ключей и 125 строк**.
  * Обязательно сохранять точный порядок секций, пустых строк и комментариев (`// ...`), а также регистр имён ключей: `Show_windows_stacked`, `Show_windows_side_by_side`, `taskbar_Settings` (изменение регистра имени ключа сломает привязку).
* **Технический формат файла:**
  * Кодировка — **UTF-8 без BOM**.
  * Переносы строк — **Unix (`LF`)**, чтобы не ломать построчный `git diff` при отправке Pull Request.
* **Заголовок файла и авторство:**
  * В комментарии в начале файла указывается название языка в формате `Language — Native Name` (например, `Russian — Русский`, `Spanish (Spain) — Español (España)`, `Arabic — العربية`, `French (France) — Français (France)`, `Chinese (Simplified) — 中文 (简体)`).
  * Строка авторства оформляется как `by: ...` — можно указать ссылку на профиль без `https://` (например, `github.com/author`), электронную почту или никнейм. При доработке существующего файла сохраняйте оригинального автора и добавляйте себя через вертикальную черту: `by: author | author2`.
* **Экранирование амперсанда (`&`):**
  * В нативных Win32-меню одиночный символ `&` воспринимается как горячая клавиша (подчёркивает следующую букву и исчезает из текста). Любой обычный амперсанд в названии пункта **обязательно удваивать (`&&`)**. Пример: для официального названия «Network & internet» в английском файле пишется `network="Network && internet"`.
* **Мнемоника `&` в ключе `develop`:**
  * Для языков на основе латиницы и кириллицы перед буквой ставится мнемоника быстрого доступа (`&Develop`, `&Développer`, `&Разработка`).
  * Для CJK-языков (`zh-CN`, `zh-TW`, `ja`, `ko`) одиночный `&` перед иероглифом или слогом хангыля не работает из-за IME-ввода — его либо опускают (`开发`), либо выносят латинскую букву в скобки в конце по стандарту Microsoft (`开发(&D)`). Для арабского и других RTL-языков решение остаётся за мейнтейнером.
* **Типографика целевого языка:**
  * Соблюдайте официальные правила пунктуации вашего языка (особенно в строках с двоеточием — `datetime`, `guid`, `tip_run_as_admin`). Например, во французском (`fr-FR`) по стандарту *Imprimerie nationale* и стайлгайду Microsoft перед `:`, `?`, `!` ставится пробел (`Nom : GUID`), а в китайском (`zh-CN`, `zh-TW`) используется полноширинное двоеточие без пробела (`名称：GUID`).
* **Переменная `@sel.count` и кавычки:**
  * Строки `copy_multiple_paths` и `tools_copy_paths` обязаны быть обёрнуты в **одинарные кавычки `'...'`**, иначе движок NSS не подставит значение переменной `@sel.count`.
  * Внутри таких строк **запрещено** использовать неэкранированный апостроф `'` — переформулируйте фразу так, чтобы его не было.
  * Переменная `@sel.count` отображается только при выделении **2 и более объектов** (всегда множественное число). Её можно вставлять внутрь предложения или выносить в скобки в конце `(@sel.count)`, если в языке сложные падежи и склонения числительных.
* **Правило аудита («Не навреди»):**
  * При обновлении уже существующего перевода изменяйте строку **только если вы на 80%+ уверены, что там ошибка** (неверный термин Windows, опечатка, устаревший термин Windows 10, смысловое несоответствие шаблону).
  * Если есть сомнения (особенно при использовании ИИ), оставляйте исходную строку без изменений и выносите её в отдельный список на проверку носителю языка.

---

## 3. Обозначения типов ключей

* **ОС (Win11)** — проверяется напрямую в интерфейсе Windows 11 (включая встроенные приложения и утилиты командной строки).
* **ОС (Win10)** — проверяется в интерфейсе Windows 10 (legacy-функции, убранные в Windows 11).
* **Не переводить** — реальное системное имя папки, бренд, формат файла или идентификатор; всегда остаётся как в `en.nss`.
* **Кастомный** — собственная строка Nilesoft Shell; переводится по смыслу с опорой на эталонные шаблоны и официальную терминологию ОС.

---

## 4. Полный справочник по всем 105 ключам

> **Совет по проверке:** большинство команд ниже запускаются через окно **«Выполнить»** (`Win + R`) или через **Командную строку** (`Win + R` → `cmd` → Enter).

### Шапка и `// shell.nss` (2 ключа)

| Ключ | Эталон (`en.nss`) | Тип | Как проверять и переводить |
| :--- | :--- | :--- | :--- |
| xxx | Welcome in english | Кастомный | Приветственная/проверочная строка. Переводится буквально как «Добро пожаловать на [название языка]» с обязательным указанием языка. Примеры: `ru:Добро пожаловать на русском`, `fr-FR:Bienvenue en français`, `zh-CN:欢迎用中文`. |
| pin_unpin | Pin/Unpin | ОС (Win11) | Два коротких глагола через `/` без пробелов — «Закрепить» и «Открепить». **Где проверить:** нажмите ПКМ по любому приложению в меню «Пуск» или на панели задач и посмотрите глаголы в пунктах «Закрепить на панели задач» / «Открепить от панели задач». Примеры: `ru:Закрепить/Открепить`, `fr-FR:Épingler/Désépingler`, `zh-CN:固定/取消固定`. |

### `// develop.nss` (3 ключа)

| Ключ | Эталон (`en.nss`) | Тип | Как проверять и переводить |
| :--- | :--- | :--- | :--- |
| develop | &Develop | Кастомный | Подменю инструментов для разработчиков (редакторы кода, утилиты). В латинице и кириллице сохраняйте мнемонику `&` перед буквой быстрого доступа; в CJK опускайте `&` или выносите как `(&D)`. Примеры: `ru:&Разработка`, `fr-FR:&Développer`, `zh-CN:开发`. |
| editors | Editors | Кастомный | Подменю текстовых редакторов и IDE (VS Code, Notepad++, Блокнот и т.д.). Примеры: `ru:Редакторы`, `fr-FR:Éditeurs`, `zh-CN:编辑器`. |
| windows_notepad | Notepad | ОС (Win11) | Официальное короткое название встроенного Блокнота **без приставки `Windows`** (для единообразия с `Edge` и `Calculator`). **Где проверить:** `Win + R` → `notepad` → посмотрите заголовок окна или название в меню «Пуск». Примеры: `ru:Блокнот`, `fr-FR:Bloc-notes`, `zh-CN:记事本`. |

### `// file-manage.nss` (25 ключей)

| Ключ | Эталон (`en.nss`) | Тип | Как проверять и переводить |
| :--- | :--- | :--- | :--- |
| file_manage | File manage | Кастомный | Подменю действий над файлами (копирование путей, смена расширений, атрибуты и т.д.). Это именно **действие/процесс**, а не программа: переводите как «Управление файлами» (аналог *File management* / *File manage*), а **не** как «Файловый менеджер» или «Менеджер файлов». Примеры: `ru:Управление файлами`, `fr-FR:Gestion des fichiers`, `zh-CN:文件管理`. |
| copy_multiple_paths | 'Copy paths of @sel.count selected items' | Кастомный | **Обязательно в одинарных кавычках `'...'`** (без неэкранированных апострофов внутри). Развёрнутый пункт копирования путей, когда выделено **2 и более** объекта (всегда множественное число). Переменную `@sel.count` нужно оставить **ровно в таком виде** — Shell сам подставит туда число. Её можно поставить внутри фразы или вынести в скобки в конце `(@sel.count)`, если в языке сложные падежи и склонения числительных. Обязательно передайте смысл, что копируются именно **пути**. Примеры: `ru:'Скопировать пути выбранных объектов (@sel.count)'`, `fr-FR:'Copier les chemins des @sel.count éléments sélectionnés'`, `zh-CN:'复制选中的 @sel.count 个项目的路径'`. |
| all | Select all | ОС (Win11) | **Единая триада выделения (`all` / `invert` / `none`).** Не переводите эти три ключа буквально как «Все / Обратить / Ничего» — берите точные команды из Проводника. **Где проверить:** откройте любой каталог в Проводнике (`Win + E`), нажмите кнопку **«Дополнительно» (три точки `...`)** в правой части верхней панели инструментов и посмотрите три команды выделения. Примеры: `ru:Выделить все`, `fr-FR:Sélectionner tout`, `zh-CN:全部选择`. |
| invert | Invert selection | ОС (Win11) | Вторая команда из той же триады (Проводник → кнопка **«Дополнительно» (три точки `...`)** на верхней панели инструментов). Примеры: `ru:Обратить выделение`, `fr-FR:Inverser la sélection`, `zh-CN:反向选择`. |
| none | Select none | ОС (Win11) | Третья команда из той же триады (Проводник → кнопка **«Дополнительно» (три точки `...`)** на верхней панели инструментов). Используйте официальную формулировку ОС, даже если в конкретном языке Microsoft сделала её короткой. Примеры: `ru:Снять выделение`, `fr-FR:Aucun`, `zh-CN:全部取消`. |
| change_extension | Change extension | Кастомный | Команда переименования расширения выбранного файла. Примеры: `ru:Изменить расширение`, `fr-FR:Modifier l'extension`, `zh-CN:更改扩展名`. |
| take_ownership | Take ownership | Кастомный | Команда назначает текущего пользователя владельцем выбранного файла или папки, чтобы получить полные права доступа к защищённым системным объектам. Можно сверить терминологию в справке `Win + R` → `cmd` → `takeown /?`, а если подходящей формулировки там нет — переведите осмысленно. Примеры: `ru:Стать владельцем`, `fr-FR:Prendre possession`, `zh-CN:获取所有权`. |
| show_hide | Show/Hide | ОС (Win11) | Два глагола через `/` — «Показать» и «Скрыть» (подменю отображения скрытых системных элементов). **Где проверить:** откройте Проводник (`Win + E`), на верхней панели инструментов рядом с кнопкой **«Дополнительно» (три точки `...`)** нажмите кнопку **«Вид»**, найдите подпункт **«Показать»** и подберите стандартный антоним «Скрыть». Примеры: `ru:Показать/Скрыть`, `fr-FR:Afficher/Masquer`, `zh-CN:显示/隐藏`. |
| system_files | System files | Кастомный | Пункт переключения видимости защищённых системных файлов ОС. Примеры: `ru:Системные файлы`, `fr-FR:Fichiers système`, `zh-CN:系统文件`. |
| file_name_extensions | File name extensions | ОС (Win11) | Переключатель отображения расширений файлов. **Где проверить:** Проводник (`Win + E`) → кнопка **«Вид»** (рядом с кнопкой «Дополнительно» / три точки) → **«Показать»** → точное название пункта про расширения файлов. Примеры: `ru:Расширения имен файлов`, `fr-FR:Extensions de noms de fichiers`, `zh-CN:文件扩展名`. |
| attributes | Attributes | ОС (Win11) | Подменю управления атрибутами файла (Скрытый, Системный, Только чтение, Архивный). **Не путать со «Свойствами» (Properties)!** **Где проверить:** ПКМ по любому файлу → «Свойства» (`Alt + Enter`) → вкладка «Общие», строка в самом низу, либо столбец «Атрибуты» в Проводнике (режим «Таблица»). Примеры: `ru:Атрибуты`, `fr-FR:Attributs`, `zh-CN:属性`. |
| register_server | Server registration | Кастомный | Заголовок подменю для утилиты `regsvr32` (регистрация и отмена регистрации `.dll`/`.ocx`). Используйте строго **нейтральное существительное** («Регистрация сервера»), а не глагол «Зарегистрировать сервер», чтобы заголовок не противоречил вложенному пункту `unregister`. Примеры: `ru:Регистрация сервера`, `fr-FR:Inscription du serveur`, `zh-CN:服务器注册`. |
| register | Register | ОС (Win11) | Действие регистрации COM-сервера (`.dll`/`.ocx`). **Где проверить:** выполните `Win + R` → `regsvr32 /?` и посмотрите глагол, которым Microsoft называет регистрацию сервера в окне справки. Примеры: `ru:Зарегистрировать`, `fr-FR:Inscrire`, `zh-CN:注册`. |
| unregister | Unregister | ОС (Win11) | Действие отмены регистрации (ключ `/u` в `regsvr32`). **Где проверить:** в том же окне `Win + R` → `regsvr32 /?` посмотрите описание параметра `/u`. Примеры: `ru:Отменить регистрацию`, `fr-FR:Annuler l'inscription`, `zh-CN:取消注册`. |
| attr_hidden | Hidden | ОС (Win11) | Атрибут файла «Скрытый». **Где проверить:** свойства любого файла (`Alt + Enter`) → вкладка «Общие» → блок «Атрибуты», либо `Win + R` → `cmd` → `attrib /?` (описание флага `H`). Примеры: `ru:Скрытый`, `fr-FR:Caché`, `zh-CN:隐藏`. |
| attr_system | System | ОС (Win11) | Атрибут файла «Системный» (во многих языках это прилагательное, а не существительное «Система» из Параметров). **Где проверить:** `Win + R` → `cmd` → `attrib /?` → описание флага `S`. Примеры: `ru:Системный`, `fr-FR:Système`, `zh-CN:系统`. |
| attr_readonly | Read-only | ОС (Win11) | Атрибут файла «Только чтение». **Где проверить:** свойства файла (`Alt + Enter`) → вкладка «Общие» → блок «Атрибуты», либо `cmd` → `attrib /?` (флаг `R`). Примеры: `ru:Только чтение`, `fr-FR:Lecture seule`, `zh-CN:只读`. |
| attr_archive | Archive | ОС (Win11) | Короткое имя атрибута «Архивный». **Не берите** длинную фразу «Файл готов к архивированию» из окна «Другие атрибуты»! **Где проверить:** `Win + R` → `cmd` → `attrib /?` → короткое название флага `A`. Примеры: `ru:Архивный`, `fr-FR:Archive`, `zh-CN:存档`. |
| created | Created | ОС (Win11) | Метка времени создания файла. **Где проверить:** свойства файла (`Alt + Enter`) → вкладка «Общие». Примеры: `ru:Создан`, `fr-FR:Créé le`, `zh-CN:创建时间`. |
| modified | Modified | ОС (Win11) | Метка времени изменения файла. **Где проверить:** свойства файла (`Alt + Enter`) → вкладка «Общие». Примеры: `ru:Изменен`, `fr-FR:Modifié le`, `zh-CN:修改时间`. |
| accessed | Accessed | ОС (Win11) | Метка времени последнего открытия/доступа. **Где проверить:** свойства файла (`Alt + Enter`) → вкладка «Общие». Примеры: `ru:Открыт`, `fr-FR:Dernier accès le`, `zh-CN:访问时间`. |
| new_folder | New folder | ОС (Win11) | Создание новой папки (имя по умолчанию в Проводнике при нажатии `Ctrl + Shift + N`). Соблюдайте Sentence case. Примеры: `ru:Новая папка`, `fr-FR:Nouveau dossier`, `zh-CN:新建文件夹`. |
| new_file | New file | Кастомный | Создание нового файла (согласуйте формулировку и регистр с `tools_new_file`). Примеры: `ru:Новый файл`, `fr-FR:Nouveau fichier`, `zh-CN:新建文件`. |
| datetime | Name: date and time | Кастомный | Пункт внутри `New folder`: создаёт папку, автоматически названную текущими датой и временем. Сохраняйте префикс «Имя: ...» с пунктуацией целевого языка, чтобы не пугать пользователя техническим термином `DateTime`. Примеры: `ru:Имя: дата и время`, `fr-FR:Nom : date et heure`, `zh-CN:名称：日期和时间`. |
| guid | Name: GUID | Кастомный | Пункт внутри `New folder`: создаёт папку с именем в формате GUID. Сохраняйте префикс «Имя: ...» и заглавную аббревиатуру `GUID`. Примеры: `ru:Имя: GUID`, `fr-FR:Nom : GUID`, `zh-CN:名称：GUID`. |

### `// goto.nss: Go to > Folder` (15 ключей)

| Ключ | Эталон (`en.nss`) | Тип | Как проверять и переводить |
| :--- | :--- | :--- | :--- |
| goto_windows | Windows | Не переводить | Открывает `C:\Windows` (`Win + R` → `%SystemRoot%`). Системная папка не переводится. |
| goto_system | System32 | Не переводить | Открывает `C:\Windows\System32` (`Win + R` → `%SystemRoot%\System32`). **Никогда не переводить как «Система»!** |
| goto_program_files | Program Files | Не переводить | Открывает `C:\Program Files` (`Win + R` → `%ProgramFiles%`). Не переводится. |
| goto_program_files_x86 | Program Files (x86) | Не переводить | Открывает `C:\Program Files (x86)` (`Win + R` → `%ProgramFiles(x86)%`). Сохранять скобки вокруг `(x86)`. |
| goto_programdata | ProgramData | Не переводить | Открывает `C:\ProgramData` (`Win + R` → `%ProgramData%`). Не переводится. |
| goto_applications | Applications | Кастомный | Виртуальная папка установленных приложений Windows (`shell:AppsFolder`). При открытии через `Win + R` → `shell:AppsFolder` Проводник всегда показывает английское `Applications` в заголовке и адресной строке, а вручную открыть эту папку нельзя. Поэтому просто переведите слово `Applications` буквально/осмысленно на свой язык. Примеры: `ru:Приложения`, `fr-FR:Applications`, `zh-CN:应用程序`. |
| goto_users | Users | ОС (Win11) | Отображаемое имя каталога `C:\Users`. **Важно:** если открыть путь через `Win + R` → `C:\Users`, Проводник покажет английское `Users` в адресной строке и заголовке. Чтобы увидеть официальное локализованное название, откройте Проводник (`Win + E`) и **вручную** зайдите на диск `C:` — там папка будет отображаться на вашем языке. Примеры: `ru:Пользователи`, `fr-FR:Utilisateurs`, `zh-CN:用户`. |
| goto_desktop | Desktop | ОС (Win11) | **Где проверить:** `Win + R` → `shell:Desktop` (или откройте Проводник вручную) → имя папки в адресной строке. Примеры: `ru:Рабочий стол`, `fr-FR:Bureau`, `zh-CN:桌面`. |
| goto_downloads | Downloads | ОС (Win11) | **Где проверить:** `Win + R` → `shell:Downloads` (или откройте Проводник вручную) → имя папки в адресной строке. Примеры: `ru:Загрузки`, `fr-FR:Téléchargements`, `zh-CN:下载`. |
| goto_pictures | Pictures | ОС (Win11) | **Где проверить:** `Win + R` → `shell:My Pictures` (или откройте Проводник вручную) → имя папки в адресной строке. Примеры: `ru:Изображения`, `fr-FR:Images`, `zh-CN:图片`. |
| goto_documents | Documents | ОС (Win11) | **Где проверить:** `Win + R` → `shell:Personal` (или откройте Проводник вручную) → имя папки в адресной строке. Примеры: `ru:Документы`, `fr-FR:Documents`, `zh-CN:文档`. |
| goto_startmenu | Start menu | ОС (Win11) | **Где проверить:** `Win + R` → `shell:Common Start Menu` (или `shell:Start Menu`) → имя папки в адресной строке Проводника. Примеры: `ru:Главное меню`, `fr-FR:Menu Démarrer`, `zh-CN:「开始」菜单`. |
| goto_profile | Profile | Кастомный | Открывает домашнюю папку пользователя (`Win + R` → `%USERPROFILE%`). Переводится как «Профиль» (или «Личная папка», если так принято в языке). Примеры: `ru:Профиль`, `fr-FR:Profil`, `zh-CN:个人文件夹`. |
| goto_appdata | AppData | Не переводить | Открывает `AppData` (`Win + R` → `%AppData%\..`). Системная папка не переводится. |
| goto_temp | Temp | Не переводить | Открывает временную папку (`Win + R` → `%Temp%`). Не переводится. |

### `// goto.nss` (27 ключей)

| Ключ | Эталон (`en.nss`) | Тип | Как проверять и переводить |
| :--- | :--- | :--- | :--- |
| folder | Folder | ОС (Win11) | Подменю «Папка» — строго **единственное число**. **Где проверить:** ПКМ на рабочем столе → «Создать» → первый пункт («Папка»). Примеры: `ru:Папка`, `fr-FR:Dossier`, `zh-CN:文件夹`. |
| all_control_panel_items | All Control Panel Items | ОС (Win11) | **Где проверить:** `Win + R` → `shell:ControlPanelFolder` (или `control` → переключить просмотр на «Мелкие значки») → посмотрите текст в адресной строке. Примеры: `ru:Все элементы панели управления`, `fr-FR:Tous les Panneaux de configuration`, `zh-CN:所有控制面板项`. |
| system | System | ОС (Win11) | Главный раздел Параметров «Система». **Не путать** с «Главной» (*Home*) и с прилагательным `attr_system` («Системный»)! **Где проверить:** `Win + R` → `ms-settings:system` → заголовок страницы и пункт в левом меню. Примеры: `ru:Система`, `fr-FR:Système`, `zh-CN:系统`. |
| about | About | ОС (Win11) | Подраздел «О системе». **Где проверить:** `Win + R` → `ms-settings:about` → заголовок страницы. Примеры: `ru:О системе`, `fr-FR:Informations système`, `zh-CN:系统信息`. |
| your_info | Your info | ОС (Win11) | Подраздел учётной записи. **Где проверить:** `Win + R` → `ms-settings:yourinfo` → заголовок страницы. Примеры: `ru:Ваши данные`, `fr-FR:Vos informations`, `zh-CN:你的信息`. |
| system_info | System information (CMD) | Кастомный | Запускает консольную команду `cmd /K systeminfo`. Всегда добавляйте `(CMD)` в конце, чтобы пользователь отличал этот пункт от раздела Параметров `about` (особенно в языках вроде `fr-FR` и `zh-CN`, где `about` и «Сведения о системе» звучат одинаково). Примеры: `ru:Сведения о конфигурации (CMD)`, `fr-FR:Informations système (CMD)`, `zh-CN:系统信息 (CMD)`. |
| search | Search | ОС (Win11) | Запускает поиск в Проводнике (`search-ms:`). Это не раздел Параметров — просто возьмите официальное слово «Поиск» с кнопки/строки поиска на панели задач или в Проводнике Windows. Примеры: `ru:Поиск`, `fr-FR:Rechercher`, `zh-CN:搜索`. |
| usb | USB | Не переводить | Подраздел USB (`Win + R` → `ms-settings:usb`). Всегда `USB`. |
| windows_update | Windows Update | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:windowsupdate` → название главного раздела в левом меню. В части языков Microsoft не переводит бренд, в части переводит. Примеры: `ru:Центр обновления Windows`, `fr-FR:Windows Update`, `zh-CN:Windows 更新`. |
| windows_defender | Windows Security | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:windowsdefender` → название раздела. Используйте актуальное имя Windows 11, а не устаревшее «Защитник Windows» (*Windows Defender*). Примеры: `ru:Безопасность Windows`, `fr-FR:Sécurité Windows`, `zh-CN:Windows 安全中心`. |
| apps | Apps | ОС (Win11) | Главный раздел Параметров «Приложения». **Где проверить:** `Win + R` → `ms-settings:appsfeatures` → название родительского раздела в левом меню Параметров. Примеры: `ru:Приложения`, `fr-FR:Applications`, `zh-CN:应用`. |
| apps_features | Installed apps | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:appsfeatures` → заголовок страницы. В Windows 11 раздел переименован (не берите старое название Windows 10 «Приложения и возможности» / *Apps & features*). Примеры: `ru:Установленные приложения`, `fr-FR:Applications installées`, `zh-CN:安装的应用`. |
| default_apps | Default apps | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:defaultapps` → заголовок страницы. Примеры: `ru:Приложения по умолчанию`, `fr-FR:Applications par défaut`, `zh-CN:默认应用`. |
| optional_features | Optional features | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:optionalfeatures` → заголовок страницы. Примеры: `ru:Дополнительные компоненты`, `fr-FR:Fonctionnalités facultatives`, `zh-CN:可选功能`. |
| startup | Startup | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:startupapps` → заголовок страницы. Примеры: `ru:Автозагрузка`, `fr-FR:Démarrage`, `zh-CN:启动`. |
| personalization | Personalization | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:personalization` → заголовок страницы. Примеры: `ru:Персонализация`, `fr-FR:Personnalisation`, `zh-CN:个性化`. |
| lockscreen | Lock screen | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:lockscreen` → заголовок страницы. Примеры: `ru:Экран блокировки`, `fr-FR:Écran de verrouillage`, `zh-CN:锁屏界面`. |
| background | Background | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:personalization-background` → заголовок страницы. Примеры: `ru:Фон`, `fr-FR:Arrière-plan`, `zh-CN:背景`. |
| colors | Colors | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:colors` → заголовок страницы. Примеры: `ru:Цвета`, `fr-FR:Couleurs`, `zh-CN:颜色`. |
| themes | Themes | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:themes` → заголовок страницы. Примеры: `ru:Темы`, `fr-FR:Thèmes`, `zh-CN:主题`. |
| start | Start | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:personalization-start` → заголовок страницы. Примеры: `ru:Пуск`, `fr-FR:Démarrer`, `zh-CN:开始`. |
| taskbar | Taskbar | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:taskbar` → заголовок страницы. Примеры: `ru:Панель задач`, `fr-FR:Barre des tâches`, `zh-CN:任务栏`. |
| network | Network && internet | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:network` → заголовок страницы. Если в локализованном названии Windows есть амперсанд `&`, **обязательно удваивайте его (`&&`)**! Примеры: `ru:Сеть и Интернет`, `fr-FR:Réseau et Internet`, `zh-CN:网络和 Internet`. |
| status | Status | ОС (Win10) | **Только Windows 10:** подраздел «Состояние» в «Параметры → Сеть и Интернет» (`ms-settings:network-status`). Если у вас нет Windows 10, уточните официальное название в интернете или у ИИ, либо в крайнем случае переведите осмысленно самостоятельно. Примеры: `ru:Состояние`, `fr-FR:État`, `zh-CN:状态`. |
| ethernet | Ethernet | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:network-ethernet` → название раздела. Проверяйте в ОС: в большинстве языков остаётся `Ethernet`, но в ряде локалей переводится. Примеры: `ru:Ethernet`, `fr-FR:Ethernet`, `zh-CN:以太网`. |
| wifi | Wi-Fi | ОС (Win11) | **Где проверить:** `Win + R` → `ms-settings:network-wifi` → название раздела. В большинстве языков `Wi-Fi`, но в некоторых локалях официально используется `WLAN`. Примеры: `ru:Wi-Fi`, `fr-FR:Wi-Fi`, `zh-CN:WLAN`. |
| connections | Network Connections | ОС (Win11) | **Где проверить:** `Win + R` → `ncpa.cpl` → точный заголовок открывшегося окна Панели управления. Примеры: `ru:Сетевые подключения`, `fr-FR:Connexions réseau`, `zh-CN:网络连接`. |

### `// terminal.nss` (1 ключ)

| Ключ | Эталон (`en.nss`) | Тип | Как проверять и переводить |
| :--- | :--- | :--- | :--- |
| tip_run_as_admin | this.title + ": hold SHIFT or RIGHT-CLICK to run as administrator" | Кастомный + ОС | Всплывающая подсказка при наведении на пункты терминала. **Обязательно сохраняйте формат выражения `this.title + ": ..."`** — `this.title` подставляет название конкретного терминала. Учитывайте пунктуацию языка перед двоеточием (` : ` во французском, `：` в китайском). Эквиваленты `SHIFT` и `RIGHT-CLICK` (например, `ПКМ`) выделяйте **ЗАГЛАВНЫМИ** для визуального акцента, а формулировку «запуск от имени администратора» сверяйте по ПКМ на любом `.exe` файле в Windows. Примеры: `ru:this.title + ": удерживайте SHIFT или нажмите ПКМ для запуска от имени администратора"`, `fr-FR:this.title + " : maintenez MAJ ou faites un CLIC DROIT pour exécuter en tant qu'administrateur"`, `zh-CN:this.title + "：按住 SHIFT 或右键单击，以管理员身份运行"`. |

### `// taskbar.nss` (12 ключей)

| Ключ | Эталон (`en.nss`) | Тип | Как проверять и переводить |
| :--- | :--- | :--- | :--- |
| win_apps | Apps | ОС (Win11) | Подменю приложений в контекстном меню панели задач. По значению совпадает с `apps`. Примеры: `ru:Приложения`, `fr-FR:Applications`, `zh-CN:应用`. |
| paint | Paint | ОС (Win11) | **Где проверить:** `Win + R` → `mspaint` → название приложения в заголовке окна или меню «Пуск». В большинстве языков остаётся `Paint`, но в CJK и некоторых других локализуется. Примеры: `ru:Paint`, `fr-FR:Paint`, `zh-CN:画图`. |
| edge | Edge | Не переводить | Короткое название браузера Microsoft Edge без приставки `Microsoft`. |
| calculator | Calculator | ОС (Win11) | Официальное короткое название встроенного Калькулятора **без приставки `Windows`**. **Где проверить:** `Win + R` → `calc` → заголовок окна. Примеры: `ru:Калькулятор`, `fr-FR:Calculatrice`, `zh-CN:计算器`. |
| windows | Windows | ОС (Win10) | **Множественное число слова «окно»** (подменю управления открытыми окнами), а **не название ОС Windows!** Примеры: `ru:Окна`, `fr-FR:Fenêtres`, `zh-CN:窗口`. |
| cascade_windows | Cascade windows | ОС (Win10) | **Только Windows 10:** ПКМ по пустому месту панели задач → расположение окон каскадом. Если у вас нет Windows 10, уточните официальное название в интернете или у ИИ, либо в крайнем случае переведите осмысленно самостоятельно. Примеры: `ru:Расположить окна каскадом`, `fr-FR:Fenêtres en cascade`, `zh-CN:层叠窗口`. |
| Show_windows_stacked | Show windows stacked | ОС (Win10) | **Только Windows 10:** ПКМ по панели задач → расположение окон стопкой. **Сохраняйте заглавную `S` в имени ключа.** Если у вас нет Windows 10, уточните официальное название в интернете или у ИИ, либо в крайнем случае переведите осмысленно самостоятельно. Примеры: `ru:Расположить окна стопкой`, `fr-FR:Afficher les fenêtres empilées`, `zh-CN:堆叠显示窗口`. |
| Show_windows_side_by_side | Show windows side by side | ОС (Win10) | **Только Windows 10:** ПКМ по панели задач → расположение окон рядом. **Сохраняйте заглавную `S` в имени ключа.** Если у вас нет Windows 10, уточните официальное название в интернете или у ИИ, либо в крайнем случае переведите осмысленно самостоятельно. Примеры: `ru:Расположить окна рядом`, `fr-FR:Afficher les fenêtres côte à côte`, `zh-CN:并排显示窗口`. |
| minimize_all_windows | Minimize all windows | ОС (Win10) | **Только Windows 10:** команда сворачивания всех окон (парная с `restore_all_windows`). Если у вас нет Windows 10, уточните официальное название в интернете или у ИИ, либо в крайнем случае переведите осмысленно самостоятельно. Примеры: `ru:Свернуть все окна`, `fr-FR:Réduire toutes les fenêtres`, `zh-CN:最小化所有窗口`. |
| restore_all_windows | Restore all windows | ОС (Win10) | **Только Windows 10:** команда восстановления всех свёрнутых окон. Если у вас нет Windows 10, уточните официальное название в интернете или у ИИ, либо в крайнем случае переведите осмысленно самостоятельно. Примеры: `ru:Восстановить все окна`, `fr-FR:Restaurer toutes les fenêtres`, `zh-CN:还原所有窗口`. |
| task_manager | Task Manager | ОС (Win11) | **Где проверить:** ПКМ по панели задач Windows 11 или `Win + R` → `taskmgr` (либо `Ctrl + Shift + Esc`) → заголовок окна. Примеры: `ru:Диспетчер задач`, `fr-FR:Gestionnaire des tâches`, `zh-CN:任务管理器`. |
| taskbar_Settings | Taskbar settings | ОС (Win11) | **Где проверить:** ПКМ по пустому месту панели задач Windows 11 → второй пункт. **Сохраняйте заглавную `S` в имени ключа.** Примеры: `ru:Параметры панели задач`, `fr-FR:Paramètres de la barre des tâches`, `zh-CN:任务栏设置`. |

### `// my-tools.nss` (20 ключей)

| Ключ | Эталон (`en.nss`) | Тип | Как проверять и переводить |
| :--- | :--- | :--- | :--- |
| tools_copy | Copy | ОС (Win11) | Обычная команда копирования. **Где проверить:** ПКМ по любому файлу или тексту в Проводнике. Примеры: `ru:Копировать`, `fr-FR:Copier`, `zh-CN:复制`. |
| tools_copy_paths | 'Copy @sel.count paths' | Кастомный | **Обязательно в одинарных кавычках `'...'`** (без неэкранированных апострофов внутри). Короткая версия `copy_multiple_paths` для компактного подменю инструментов (должна быть заметно короче длинного варианта; `@sel.count` всегда 2+ объекта). Примеры: `ru:'Копировать пути (@sel.count)'`, `fr-FR:'Copier les chemins (@sel.count)'`, `zh-CN:'复制 @sel.count 个路径'`. |
| tools_new_file | New file | Кастомный | Создание нового файла (должно совпадать с `new_file`). Примеры: `ru:Новый файл`, `fr-FR:Nouveau fichier`, `zh-CN:新建文件`. |
| tools_new_txt | Text file (.txt) | Кастомный | Переводится только «Текстовый файл», расширение `(.txt)` оставляется как есть. Примеры: `ru:Текстовый файл (.txt)`, `fr-FR:Fichier texte (.txt)`, `zh-CN:文本文件 (.txt)`. |
| tools_new_md | Markdown (.md) | Не переводить | Имя формата и расширение не переводятся. |
| tools_new_py | Python (.py) | Не переводить | Имя языка и расширение не переводятся. |
| tools_system | System | Кастомный | Подменю системных утилит (перезапуск Проводника, питание и т.д.). Используйте то же существительное, что и в ключе `system`. Примеры: `ru:Система`, `fr-FR:Système`, `zh-CN:系统`. |
| tools_restart_explorer | Restart Explorer | ОС (Win11) | Перезапуск процесса `explorer.exe`. **Где проверить:** откройте Диспетчер задач (`Ctrl + Shift + Esc`) → найдите процесс «Проводник» (*Windows Explorer* / *File Explorer*), нажмите по нему ПКМ и посмотрите точное название команды «Перезапустить» + официальное название Проводника в ОС. Примеры: `ru:Перезапустить Проводник`, `fr-FR:Redémarrer l'Explorateur`, `zh-CN:重启文件资源管理器`. |
| tools_empty_recycle_bin | Empty Recycle Bin | ОС (Win11) | **Где проверить:** ПКМ по значку «Корзина» на рабочем столе (или откройте `Win + R` → `shell:RecycleBinFolder` → кнопка очистки на панели инструментов). Примеры: `ru:Очистить корзину`, `fr-FR:Vider la Corbeille`, `zh-CN:清空回收站`. |
| tools_flush_dns | Flush DNS | Кастомный | Запускает `ipconfig /flushdns`. Переводите естественным для языка техническим термином (например, «Очистить кэш DNS»). Примеры: `ru:Очистить кэш DNS`, `fr-FR:Vider le cache DNS`, `zh-CN:刷新 DNS 缓存`. |
| tools_god_mode | God Mode | Не переводить | Устоявшееся название скрытой папки инструментов Windows (`GodMode.{ED7BA470-...}`). Остаётся `God Mode`. |
| tools_lock | Lock | ОС (Win11) | **Где проверить:** меню «Пуск» → нажмите на аватар профиля (либо экран `Ctrl + Alt + Del`) → пункт блокировки. Примеры: `ru:Блокировка`, `fr-FR:Verrouiller`, `zh-CN:锁定`. |
| tools_sleep | Sleep | ОС (Win11) | **Где проверить:** меню «Пуск» → кнопка «Выключение» (питание) → пункт сна. Примеры: `ru:Спящий режим`, `fr-FR:Mettre en veille`, `zh-CN:睡眠`. |
| tools_sign_out | Sign out | ОС (Win11) | **Где проверить:** меню «Пуск» → аватар профиля (или `Ctrl + Alt + Del`, или `Win + X` → «Завершение работы или выход из системы»). Примеры: `ru:Выйти`, `fr-FR:Se déconnecter`, `zh-CN:注销`. |
| tools_restart | Restart | ОС (Win11) | **Где проверить:** меню «Пуск» → кнопка «Выключение» (питание). Примеры: `ru:Перезагрузка`, `fr-FR:Redémarrer`, `zh-CN:重启`. |
| tools_shut_down | Shut down | ОС (Win11) | **Где проверить:** меню «Пуск» → кнопка «Выключение» (питание). Примеры: `ru:Завершение работы`, `fr-FR:Arrêter`, `zh-CN:关机`. |
| tools_confirm_empty_recycle_bin | Permanently delete everything in the Recycle Bin? | Кастомный | Диалог подтверждения перед очисткой Корзины. Используйте официальное название «Корзины» в вашем языке и обязательно сохраните акцент на безвозвратном удалении. Примеры: `ru:Безвозвратно удалить все содержимое корзины?`, `fr-FR:Supprimer définitivement tout le contenu de la Corbeille ?`, `zh-CN:要永久删除回收站中的所有项目吗？`. |
| tools_confirm_sign_out | Sign out now? Unsaved work will be lost. | Кастомный | Диалог подтверждения выхода из учётной записи с предупреждением о потере несохранённых данных. Примеры: `ru:Выйти из системы сейчас? Несохраненные данные будут потеряны.`, `fr-FR:Se déconnecter maintenant ? Tout travail non enregistré sera perdu.`, `zh-CN:现在注销吗？未保存的工作将会丢失。`. |
| tools_confirm_restart | Restart the computer now? Unsaved work will be lost. | Кастомный | Диалог подтверждения перезагрузки ПК с предупреждением о потере несохранённых данных. Примеры: `ru:Перезагрузить компьютер сейчас? Несохраненные данные будут потеряны.`, `fr-FR:Redémarrer l'ordinateur maintenant ? Tout travail non enregistré sera perdu.`, `zh-CN:现在重启计算机吗？未保存的工作将会丢失。`. |
| tools_confirm_shut_down | Shut down the computer now? Unsaved work will be lost. | Кастомный | Диалог подтверждения выключения ПК с предупреждением о потере несохранённых данных. Примеры: `ru:Выключить компьютер сейчас? Несохраненные данные будут потеряны.`, `fr-FR:Arrêter l'ordinateur maintenant ? Tout travail non enregistré sera perdu.`, `zh-CN:现在关闭计算机吗？未保存的工作将会丢失。`. |

---

## 5. Эталонный шаблон (`en.nss`)

Используйте этот файл как эталон структуры (строго 105 ключей / 125 строк):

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