ScriptName ShelbyExtendedMisc

;/
    Returns True if the DLL exists in Data/SKSE/Plugins (installed, not necessarily loaded in Mod managers).
    The ".dll" extension is optional.
    E.g: DoesPluginExist("yourPluginName")

    If DoesPluginExist("yourPluginName")
        Debug.Notification("This DLL exists")
    EndIf
/;
Bool Function DoesPluginExist(String asDllName) Global Native

;/
    Returns True if the file with the specified extension exists in the given directory path (relative to the Skyrim root folder).
    The leading dot in asExtension is optional (e.g., "json" or ".json"), and including the extension in asFileName is also optional.
    E.g: DoesFileExistWithExtension("Data/SKSE/Plugins", "json", "MyConfig")

    If DoesFileExistWithExtension("Data/SKSE/Plugins", "json", "MyConfig")
        Debug.Notification("This file exists")
    EndIf
/;
Bool Function DoesFileExistWithExtension(String asDirPath, String asExtension, String asFileName) Global Native
