#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include <Windows.h>

namespace localstorage {
    
    // Get the directory where the exe is running
    std::string GetExecutableDirectory() {
        char buffer[MAX_PATH];
        GetModuleFileNameA(NULL, buffer, MAX_PATH);
        std::filesystem::path exePath(buffer);
        return exePath.parent_path().string();
    }

    class LocalStorageManager {
    private:
        std::string configPath;

    public:
        LocalStorageManager() {
            configPath = GetExecutableDirectory() + "\\skins_config.json";
        }

        // Save user skin configuration to local JSON file
        bool SaveConfig(const std::string& profileName, const nlohmann::json& skinData) {
            try {
                nlohmann::json allConfigs;

                // Load existing configs if file exists
                if (std::filesystem::exists(configPath)) {
                    std::ifstream file(configPath);
                    if (file.is_open()) {
                        file >> allConfigs;
                        file.close();
                    }
                }

                // Update or create profile
                allConfigs["profiles"][profileName] = skinData;
                allConfigs["last_profile"] = profileName;
                allConfigs["last_updated"] = std::time(nullptr);

                // Write to file
                std::ofstream file(configPath);
                if (file.is_open()) {
                    file << allConfigs.dump(4); // Pretty print with 4 spaces
                    file.close();
                    std::cout << "Configuration saved to: " << configPath << std::endl;
                    return true;
                }
                return false;
            }
            catch (const std::exception& e) {
                std::cerr << "Error saving config: " << e.what() << std::endl;
                return false;
            }
        }

        // Load user skin configuration from local JSON file
        nlohmann::json LoadConfig(const std::string& profileName) {
            try {
                if (!std::filesystem::exists(configPath)) {
                    std::cout << "Config file not found: " << configPath << std::endl;
                    return nlohmann::json();
                }

                std::ifstream file(configPath);
                if (!file.is_open()) {
                    std::cerr << "Failed to open config file" << std::endl;
                    return nlohmann::json();
                }

                nlohmann::json allConfigs;
                file >> allConfigs;
                file.close();

                if (allConfigs.contains("profiles") && allConfigs["profiles"].contains(profileName)) {
                    std::cout << "Configuration loaded from: " << configPath << std::endl;
                    return allConfigs["profiles"][profileName];
                }

                std::cout << "Profile not found: " << profileName << std::endl;
                return nlohmann::json();
            }
            catch (const std::exception& e) {
                std::cerr << "Error loading config: " << e.what() << std::endl;
                return nlohmann::json();
            }
        }

        // Get all profile names
        std::vector<std::string> GetAllProfiles() {
            std::vector<std::string> profiles;
            try {
                if (!std::filesystem::exists(configPath)) {
                    return profiles;
                }

                std::ifstream file(configPath);
                if (!file.is_open()) {
                    return profiles;
                }

                nlohmann::json allConfigs;
                file >> allConfigs;
                file.close();

                if (allConfigs.contains("profiles")) {
                    for (auto& [key, value] : allConfigs["profiles"].items()) {
                        profiles.push_back(key);
                    }
                }
            }
            catch (const std::exception& e) {
                std::cerr << "Error getting profiles: " << e.what() << std::endl;
            }
            return profiles;
        }

        // Delete a profile
        bool DeleteProfile(const std::string& profileName) {
            try {
                if (!std::filesystem::exists(configPath)) {
                    return false;
                }

                std::ifstream file(configPath);
                nlohmann::json allConfigs;
                file >> allConfigs;
                file.close();

                if (allConfigs.contains("profiles") && allConfigs["profiles"].contains(profileName)) {
                    allConfigs["profiles"].erase(profileName);

                    std::ofstream outFile(configPath);
                    outFile << allConfigs.dump(4);
                    outFile.close();
                    std::cout << "Profile deleted: " << profileName << std::endl;
                    return true;
                }
                return false;
            }
            catch (const std::exception& e) {
                std::cerr << "Error deleting profile: " << e.what() << std::endl;
                return false;
            }
        }

        // Get config file path
        std::string GetConfigPath() const {
            return configPath;
        }
    };
}
