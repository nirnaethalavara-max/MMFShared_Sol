// Lb25.cpp : Определяет точку входа для приложения.
//
#include <windows.h>
#include <windowsx.h>

#include "resource.h" 
#include "framework.h"
#include "Lb25.h"

static HANDLE hMapFile;
static LPVOID lpvFile;

BOOL CALLBACK		Dlg_ProcSharedMem(HWND, UINT,	WPARAM, LPARAM);
BOOL				Dlg_OnInitDialog2(HWND hwnd, HWND hwndFocus, LPARAM lParam);
void				Dlg_OnCommand2(HWND hwnd, int id, HWND hwndCtl,	UINT codeNotify);

int WINAPI WinMain(HINSTANCE hinstExe,
	HINSTANCE hinstPrev,
	LPSTR lpszCmdLine,
	int nCrndShow)
{
	DialogBox(hinstExe, MAKEINTRESOURCE(IDD_DIALOG1),
		NULL, (DLGPROC)Dlg_ProcSharedMem);
	return (0);
}

BOOL CALLBACK Dlg_ProcSharedMem(HWND hDlg, UINT uMsg,
	WPARAM wParam, LPARAM lParam) 
{
	BOOL fProcessed = TRUE;
	switch (uMsg)
	{
		HANDLE_MSG(hDlg, WM_INITDIALOG, Dlg_OnInitDialog2);
		HANDLE_MSG(hDlg, WM_COMMAND, Dlg_OnCommand2);
	default:
		fProcessed = FALSE;
		break;
	}
	return(fProcessed);
}

BOOL Dlg_OnInitDialog2(HWND hwnd, HWND hwndFocus, LPARAM lParam)
{
	// Спрабуем стварыць або адкрыць іменаваны мапінг у файле падпампоўкі
	hMapFile = CreateFileMapping(
		INVALID_HANDLE_VALUE,
		NULL,
		PAGE_READWRITE,
		0,
		1024,
		TEXT("MySharedMem") // Імя аб'екта для сувязі паміж працэсамі
	);

	if (hMapFile == NULL) {
		MessageBox(hwnd, TEXT("Не ўдалося стварыць Shared Memory!"), TEXT("Памылка"), MB_OK);
		return TRUE;
	}

	// Адлюстроўваем у памяць
	lpvFile = MapViewOfFile(hMapFile, FILE_MAP_ALL_ACCESS, 0, 0, 1024);

	if (lpvFile == NULL) {
		MessageBox(hwnd, TEXT("Не ўдалося адлюстраваць памяць!"), TEXT("Памылка"), MB_OK);
		CloseHandle(hMapFile);
	}

	return TRUE;
}


void Dlg_OnCommand2(HWND hwnd, int id, HWND hwndCtl, UINT codeNotify)
{
	switch (id)
	{
	case IDC_BUTTON_WRITE: // Дадаем case для кнопкі запісу
		// ЗАПІС: з Edit у памяць
		// Выкарыстоўваем GetDlgItemTextA (ANSI), калі lpvFile — гэта char*
		GetDlgItemTextA(hwnd, IDC_EDIT1, (char*)lpvFile, 1024);
		MessageBox(hwnd, TEXT("Дадзеныя запісаны ў Shared Memory"), TEXT("IPC"), MB_OK);
		break;

	case IDC_BUTTON_READ: // Дадаем case для кнопкі чытання
		// ЧЫТАННЕ: з памяці ў Edit
		SetDlgItemTextA(hwnd, IDC_EDIT1, (char*)lpvFile);
		break;

	case IDOK:
	case IDCANCEL:
		EndDialog(hwnd, id);
		break;
	}
}
