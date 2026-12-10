#include "SystemPlus.h"
#include "Include/PapyrusNames.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <string>

namespace SystemPlus {
    bool EndsWithCaseInsensitive(std::string_view str, std::string_view suffix) {
        if (str.size() < suffix.size()) return false;
        return std::equal(suffix.rbegin(), suffix.rend(), str.rbegin(),
            [](char a, char b) {
                return std::tolower(static_cast<unsigned char>(a)) ==
                       std::tolower(static_cast<unsigned char>(b));
            });
    }

    bool DoesFileExistWithExtension(const std::filesystem::path& a_dirPath, std::string a_extension, std::string a_fileName) {
        if (a_fileName.empty() || a_extension.empty()) {
            return false;
        }

        if (a_extension.front() != '.') {
            a_extension.insert(0, 1, '.');
        }

        if (!EndsWithCaseInsensitive(a_fileName, a_extension)) {
            a_fileName += a_extension;
        }

        std::error_code ec;
        return std::filesystem::exists(a_dirPath / a_fileName, ec);
    }

    bool DoesExist(std::string a_dllName) {
        return DoesFileExistWithExtension("Data/SKSE/Plugins", ".dll", std::move(a_dllName));
    }

    bool DoesPluginExist(RE::StaticFunctionTag*, RE::BSFixedString a_dllName) {
        return DoesExist(a_dllName.c_str());
    }

    bool DoesFileExistExtension(RE::StaticFunctionTag*, RE::BSFixedString a_dirPath, RE::BSFixedString a_extension, RE::BSFixedString a_fileName) {
        return DoesFileExistWithExtension(a_dirPath.c_str(), a_extension.c_str(), a_fileName.c_str());
    }

    void Register(RE::BSScript::IVirtualMachine* a_vm) {
        a_vm->RegisterFunction(PapyrusNames::fDoesPluginExist, PapyrusNames::PapyrusSystemScript, DoesPluginExist);
        a_vm->RegisterFunction(PapyrusNames::fDoesPluginExistExtension, PapyrusNames::PapyrusSystemScript, DoesFileExistExtension);
    }
}
