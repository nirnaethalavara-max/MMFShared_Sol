# Lb25 (MMFShare) — Міжпрацэснае ўзаемадзеянне праз агульную памяць у Win32 API

*[Беларуская](#беларуская) | [English](#english)*

---

## Беларуская

Навучальны дэсктопны праект на мове **C++** з выкарыстаннем **Win32 API** (Visual Studio, лабараторная работа № 2–5), прысвечаны арганізацыі міжпрацэснага ўзаемадзеяння (IPC) у Windows з дапамогай файлаў, якія праецыруюцца ў памяць (Memory-Mapped Files / Shared Memory).

### Функцыянал праграмы

Праект уключае два варыянты рэалізацыі дыялогавага інтэрфейсу (`DialogBox` + макрасы `HANDLE_MSG` з `windowsx.h`) для абмену тэкставымі данымі паміж некалькімі запушчанымі экзэмплярамі праграмы:

#### 1. Класічны варыянт кіравання жыццёвым цыклам мапінгу (`IDD_MMFSHARE`)
* **Стварэнне агульнай памяці (`IDC_CREATEFILE`):** выдзяленне блока агульнай памяці памерам 4 КБ у сістэмным файле падпампоўкі (`CreateFileMapping` з імем `MMFSharedData`), праецыраванне яго ў адрасную прастору працэсу (`MapViewOfFile`) і запіс тэксту з поля ўводу (`Edit_GetText`).
* **Кантроль унікальнасці:** праверка `GetLastError() == ERROR_ALREADY_EXISTS` для прадухілення паўторнага стварэння ўжо існуючага аб'екта мапінгу і дынамічнае кіраванне даступнасцю кнопак (`Button_Enable`).
* **Адкрыццё і чытанне (`IDC_OPENFILE`):** падключэнне іншага працэсу да існуючага сегмента памяці праз `OpenFileMapping`, счытванне даных і іх вывад у элемент кіравання `EDIT` (`Edit_SetText`).
* **Вызваленне рэсурсаў (`IDC_CLOSEFILE`):** адмена праецыравання (`UnmapViewOfFile`) і закрыццё дэскрыптара файла (`CloseHandle`).

#### 2. Спрошчаны варыянт сінхранізацыі буфера (`IDD_DIALOG1`)
* **Ініцыялізацыя пры запуску (`WM_INITDIALOG`):** аўтаматычнае стварэнне або падключэнне да іменаванага сегмента памяці `MySharedMem` памерам 1024 байты і пастаяннае праецыраванне ў адрасную прастору працэсу.
* **Аператыўны запіс і чытанне (`IDC_BUTTON_WRITE`, `IDC_BUTTON_READ`):** імгненны абмен радкамі паміж некалькімі вокнамі праграмы праз `GetDlgItemTextA` і `SetDlgItemTextA`.

### Структура рашэння
* **`Lb25.cpp`** — рэалізацыя дыялогавага акна `IDD_DIALOG1` з пастаянным мапінгам `MySharedMem` для хуткага запісу і чытання даных.
* **`MMFShare.cpp` (модуль `IDD_MMFSHARE`)** — пашыраная рэалізацыя з пакрокавым стварэннем, адкрыццём і закрыццём файла мапінгу `MMFSharedData` і кіраваннем станам кнопак.

### Тэхналогіі і патрабаванні
* **Мова:** C++
* **API:** Windows API (Memory-Mapped Files, IPC, Dialog Boxes, Message Crackers `windowsx.h`)
* **Асяроддзе распрацоўкі:** Microsoft Visual Studio (Windows SDK 10.0)
* **Платформы зборкі:** `x64`, `Win32` (`Debug` / `Release`)

### Зборка і запуск
1. Клануйце рэпазіторый або спампуйце архіў з кодам.
2. Адкрыйце файл рашэння (`.sln`) у **Visual Studio**.
3. Збярыце праект (`Ctrl + Shift + B`) і запусціце **два або больш экзэмпляры** праграмы адначасова (`Lb25.exe`).
4. Увядзіце тэкст у адным акне, захавайце яго ў агульную памяць і прачытайце ў іншым акне.

---

## English

An educational **C++** desktop project built with the **Win32 API** in Visual Studio (Lab Work #2–5), demonstrating Inter-Process Communication (IPC) in Windows using Memory-Mapped Files (Shared Memory).

### Features Overview

The project includes two dialog-based implementations (`DialogBox` + `HANDLE_MSG` message crackers from `windowsx.h`) for exchanging text data between multiple running instances of the application:

#### 1. Explicit Mapping Lifecycle Management (`IDD_MMFSHARE`)
* **Shared Memory Creation (`IDC_CREATEFILE`):** allocates a 4 KB shared memory block backed by the system paging file (`CreateFileMapping` named `MMFSharedData`), maps a view into the process address space (`MapViewOfFile`), and writes text from the input field (`Edit_GetText`).
* **Duplicate Prevention:** checks `GetLastError() == ERROR_ALREADY_EXISTS` to prevent recreating an existing mapping object and dynamically toggles button states (`Button_Enable`).
* **Opening & Reading (`IDC_OPENFILE`):** connects another process instance to the existing memory segment via `OpenFileMapping`, reads the stored data, and displays it in the `EDIT` control (`Edit_SetText`).
* **Resource Cleanup (`IDC_CLOSEFILE`):** unmaps the memory view (`UnmapViewOfFile`) and closes the mapping handle (`CloseHandle`).

#### 2. Persistent Buffer IPC Mode (`IDD_DIALOG1`)
* **Startup Initialization (`WM_INITDIALOG`):** automatically creates or opens a 1024-byte named shared memory block (`MySharedMem`) and keeps it mapped throughout the dialog's lifetime.
* **Direct Read/Write (`IDC_BUTTON_WRITE`, `IDC_BUTTON_READ`):** instant string exchange across multiple application windows using `GetDlgItemTextA` and `SetDlgItemTextA`.

### Solution Structure
* **`Lb25.cpp`** — implementation of `IDD_DIALOG1` with a persistent `MySharedMem` mapping for quick read/write operations.
* **`MMFShare.cpp` (`IDD_MMFSHARE` module)** — full lifecycle implementation for creating, opening, and closing the `MMFSharedData` file mapping with UI state control.

### Tech Stack & Requirements
* **Language:** C++
* **API:** Windows API (Memory-Mapped Files, IPC, Dialog Boxes, Message Crackers `windowsx.h`)
* **IDE:** Microsoft Visual Studio (Windows SDK 10.0)
* **Build Platforms:** `x64`, `Win32` (`Debug` / `Release`)

### Build & Run
1. Clone the repository or download the source archive.
2. Open the `.sln` solution file in **Visual Studio**.
3. Build the solution (`Ctrl + Shift + B`) and launch **two or more instances** of the compiled executable (`Lb25.exe`).
4. Enter text in one window, write it to shared memory, and read it from the other instance.
