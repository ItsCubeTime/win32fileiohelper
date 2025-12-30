//#include <IsolatedWindowsEnvironmentUtils.h>
#include <windows.h>
//#include <WinBase.h>
//extern "C" __declspec(dllexport) LPWSTR __cdecl getImageWidth(LPWSTR parentPath, LPWSTR childPath);
extern "C" __declspec(dllexport) LPWSTR __cdecl GetPropertyValue(LPWSTR pszFilename, PCWSTR pszCanonicalName);