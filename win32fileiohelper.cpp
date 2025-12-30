#pragma once
#include "pch.h"
//#include "framework.h"
#include "win32fileiohelper.h"
//#include <Windows.h>
//#include <shlobj.h>
//#include <shlwapi.h>
//#include <UIAutomationClient.h> 
//#include <shobjidl.h>
#include <shobjidl_core.h>
#include <propsys.h> 
//#include <propvarutil.h>
//#include <propkey.h>
//#include <strsafe.h> 

#define DEBUGMODE
#ifdef DEBUGMODE
	// Anything wrapped with DBG(...) will be omitted when DEBUGMODE is not defined
	#define DBG(something) something
	#include <iostream>
#else 
	#define DBG(something)
#endif
HRESULT GetPropertyStore(PCWSTR pszFilename, GETPROPERTYSTOREFLAGS gpsFlags, IPropertyStore** ppps)
{
    WCHAR szExpanded[MAX_PATH];
    HRESULT hr = ExpandEnvironmentStrings(pszFilename, szExpanded, ARRAYSIZE(szExpanded)) ? S_OK : HRESULT_FROM_WIN32(GetLastError());
    if (SUCCEEDED(hr))
    {
        WCHAR szAbsPath[MAX_PATH];
        hr = _wfullpath(szAbsPath, szExpanded, ARRAYSIZE(szAbsPath)) ? S_OK : E_FAIL;
        if (SUCCEEDED(hr))
        {
            hr = SHGetPropertyStoreFromParsingName(szAbsPath, NULL, gpsFlags, IID_PPV_ARGS(ppps));
        }
    }
    return hr;
}
LPWSTR FetchPropertyString(IPropertyStore* pps, REFPROPERTYKEY key, PCWSTR pszCanonicalName)
{
    PROPVARIANT propvarValue = { 0 };
    HRESULT hr = pps->GetValue(key, &propvarValue);
    if (SUCCEEDED(hr))
    {
        PWSTR pszDisplayValue = NULL;
        hr = PSFormatForDisplayAlloc(key, propvarValue, PDFF_DEFAULT, &pszDisplayValue);
        if (SUCCEEDED(hr))
        {
           DBG(wprintf(L"FetchPropertyString success for '%s'. Value is '%s'\n", pszCanonicalName, pszDisplayValue));
            return pszDisplayValue;
            CoTaskMemFree(pszDisplayValue);
        } else
           DBG(wprintf(L"PSFormatForDisplayAlloc failed for '%s'. Error code '%lx'\n", pszCanonicalName, hr));
        PropVariantClear(&propvarValue);
    } else
       DBG(wprintf(L"IPropertyStore->GetValue failed for '%s'. Error code '%lx'\n", pszCanonicalName, hr));
    return (LPWSTR)L"";
}
extern "C" __declspec(dllexport) LPWSTR __cdecl GetPropertyValue(LPWSTR pszFilename, LPCWSTR pszCanonicalName)
{
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (!SUCCEEDED(hr))
       DBG(wprintf(L"Error %x: calling CoInitializeEx.\n", hr));
    // Convert the Canonical name of the property to PROPERTYKEY
    PROPERTYKEY key;
    hr = PSGetPropertyKeyFromName(pszCanonicalName, &key);
    if (SUCCEEDED(hr))
    {
        IPropertyStore* pps = NULL;

        // Call the helper to get the property store for the initialized item
        hr = GetPropertyStore(pszFilename, GPS_DEFAULT, &pps);
        if (SUCCEEDED(hr))
        {
            LPWSTR returnVal = FetchPropertyString(pps, key, pszCanonicalName);
            pps->Release();
            CoUninitialize();
            return returnVal;
        }
        else
        {
           DBG(wprintf(L"Error %x: getting the propertystore for the item.\n", hr));
        }
    }
    else
    {
       DBG(wprintf(L"Invalid property specified '%s'. Error code '%lx'\n", pszCanonicalName, hr));
    }
    CoUninitialize();
    return (LPWSTR)L"";
}
//extern "C" __declspec(dllexport) LPWSTR __cdecl getImageWidth(LPWSTR parentPath, LPWSTR childPath) // https://github.com/bluescan/dyndns46/blob/c2f9aa29dedf078c10939a0f26e4886b83f802ba/Tacent/Modules/System/Src/tFile.cpp
//{
	//CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
	////printf()
	//DBG(std::cout << "getImageWidth" << std::endl;)
	//IShellFolder* desktopInterface = 0;
	//SHGetDesktopFolder(&desktopInterface);
	//DBG(std::cout << "desktopInterface" << desktopInterface << std::endl;)
	//IShellFolder2* shellFolder2 = 0;
	//LPITEMIDLIST pidl = 0; 
	//DBG(std::cout << "getImageWidth2" << std::endl;)
	//	//OLECHAR olePath[MAX_PATH];
	//	//SHG
	//	//MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, fileDir, -1, olePath, MAX_PATH);
	//	//desktopInterface->ParseDisplayName(0, 0, parentPath, 0, &pidl, 0); // retrieve pidl
	//pidl = ILCreateFromPath(parentPath);
	//desktopInterface->BindToObject
	//(
	//	pidl, 0, 
	//	IID_IShellFolder2, (void**)&shellFolder2
	//); // retrive shellFolder2 
	//DBG(std::cout << "shellFolder2" << shellFolder2 << std::endl;)
	//DBG(std::cout << "getImageWidth3" << &pidl << std::endl;)


	//LPITEMIDLIST absoluteChildPidl = 0;
	//desktopInterface->ParseDisplayName(0, 0, parentPath, 0, &absoluteChildPidl, 0); // retrieve pidl
	//DBG(std::cout << "getImageWidth3.5" << shellFolder2 << std::endl;)
	////LPITEMIDLIST relativeChildPidl=ILFindChild(pidl, absoluteChildPidl);
	//LPITEMIDLIST relativeChildPidl = 0;
	//shellFolder2->ParseDisplayName(0, 0, childPath, 0, &relativeChildPidl, 0);
	//SHELLDETAILS shellDetails= SHELLDETAILS();
	//DBG(std::cout << "getImageWidth4" << relativeChildPidl << &shellDetails << std::endl;)
	//shellFolder2->GetDetailsOf(relativeChildPidl,31,&shellDetails);
	////_STREET a;
	//DBG(std::cout << "getImageWidth5" << std::endl;)
	//WCHAR detail[33];
	//DBG(std::cout << "getImageWidth6" << std::endl;)
	//StrRetToBuf(&shellDetails.str, relativeChildPidl, detail, 32);
	//CoUninitialize();
	//return detail;
	////return &(shellDetails->str);










    //HRESULT hr = CoInitialize(nullptr);
    //if (FAILED(hr))
    //    return (LPWSTR)L"[error] CoInitialize failed";


    //PIDLIST_ABSOLUTE pidlFile = nullptr;
    //SFGAOF sfgao;
    //hr = SHParseDisplayName(childPath, nullptr, &pidlFile, 0, &sfgao);
    //if (FAILED(hr))
    //{
    //    CoUninitialize();
    //    return (LPWSTR)L"[error] SHParseDisplayName failed";
    //}

    //IShellFolder* desktop = nullptr;
    //hr = SHGetDesktopFolder(&desktop);
    //if (FAILED(hr))
    //{
    //    CoTaskMemFree(pidlFile);
    //    CoUninitialize();
    //    return (LPWSTR)L"[error] SHGetDesktopFolder failed";
    //}

    //IShellFolder2* folder = nullptr;
    //PCUITEMID_CHILD pidlChild = nullptr;

    //hr = SHBindToParent(
    //    pidlFile,
    //    IID_IShellFolder2,
    //    reinterpret_cast<void**>(&folder),
    //    &pidlChild
    //);

    //if (FAILED(hr))
    //{
    //    desktop->Release();
    //    CoTaskMemFree(pidlFile);
    //    CoUninitialize();
    //    return (LPWSTR)L"[error] SHBindToParent failed";
    //}

    //SHELLDETAILS details{};
    //hr = folder->GetDetailsOf(pidlChild, 31, &details);
    //if (SUCCEEDED(hr))
    //{
    //    wchar_t buffer[512];
    //    if (StrRetToBufW(&details.str, pidlChild, buffer, 512) == S_OK)
    //    {
    //        std::wcout << L"[success] " << buffer << L"\n";
    //        return buffer;
    //    }
    //}

    //folder->Release();
    //desktop->Release();
    //CoTaskMemFree(pidlFile);
    //CoUninitialize();






    //HRESULT hr = CoInitialize(nullptr);
    //if (FAILED(hr))
    //    return (LPWSTR)L"[error] CoInitialize failed";


    //IShellDispatch* pShell = nullptr;

    //hr = CoCreateInstance(
    //    CLSID_Shell,
    //    nullptr,
    //    CLSCTX_INPROC_SERVER,
    //    IID_IShellDispatch,
    //    reinterpret_cast<void**>(&pShell)
    //);

    //if (SUCCEEDED(hr))
    //{
    //    //Folder();
    //    //pShell->NameSpace(IShellNameSpace)
    //    
    //    pShell->Release();
    //}
    //else
    //{
    //    return (LPWSTR)L"[error] CoCreateInstance failed";
    //}

    //CoUninitialize();



    //LPITEMIDLIST parentAbsolutePidl = ILCreateFromPathW(parentPath);
    //LPCITEMIDLIST childAbsolutePidl = ILCreateFromPathW(childPath);
    //LPCITEMIDLIST childRelativePidl = ILFindChild(parentAbsolutePidl, childAbsolutePidl);
    //DBG(std::cout << "childRelativePidl" << childRelativePidl << std::endl;)
    //IShellFolder* shellFolder = 0;
    //SHBindToObject(0, parentAbsolutePidl, 0, IID_IShellFolder, (void**)& shellFolder);
    //DBG(std::cout << "shellFolder" << shellFolder << std::endl;)

    //ShellFolderItem* shellFolderItem = 0;
    ////shellFolderItem->
    //SHBindToObject(0, parentAbsolutePidl, 0, IID_IShellFolder, (void**)&shellFolder);
    //ExtendedProperty
    //IShellItem* shellItem = 0;
    //SHCreateShellItem(parentAbsolutePidl, shellFolder, childRelativePidl, &shellItem);
    //IShellItem2* a = 0;
    //a->GetProperty
    //IID_FolderItem
    //ExtendedProperty =
    //return (LPWSTR)L"";
//}