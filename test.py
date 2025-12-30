# print()
# import fast

# parentFolder=fast.files.File(fast.files.File(__file__).getParentFolder())
# imageFile=parentFolder/'testImage.png'
# dllFile=parentFolder/'x64/Release/win32fileiohelper.dll'

# import ctypes

# win32fileiohelper=ctypes.WinDLL(str(dllFile))
# print(imageFile)
# win32fileiohelper.GetPropertyValue.restype=ctypes.c_wchar_p
# print(win32fileiohelper.GetPropertyValue(str(imageFile).replace('/','\\'),"System.Image.Dimensions"))
# # print(win32fileiohelper.GetPropertyValue(str(imageFile).replace('/','\\'),"System.Author"))
# # win32fileiohelper.getImageWidth("getImageWidth:"+str(parentFolder),str(imageFile.getName()))