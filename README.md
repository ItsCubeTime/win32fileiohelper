A dll that exposes the following function:
```cpp
extern "C" __declspec(dllexport) LPWSTR __cdecl GetPropertyValue(LPWSTR pszFilename, LPCWSTR pszCanonicalName)
```
Example usage in `test.py`

Adapted from https://github.com/microsoft/Windows-classic-samples/blob/adf93f04125e0b5bd84ad0a9a073f7fea993a360/Samples/Win7Samples/winui/shell/appplatform/PropertyEdit/PropertyEdit.cpp
