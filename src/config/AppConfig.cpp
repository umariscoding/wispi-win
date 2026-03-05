#include "AppConfig.hpp"
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace AppConfig {

static std::optional<std::string> LoadEnvFile() {
    // Try to load from .env in current directory
    std::ifstream file(".env");
    if (!file.is_open()) {
        return std::nullopt;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        size_t eq = line.find('=');
        if (eq != std::string::npos) {
            std::string key = line.substr(0, eq);
            std::string value = line.substr(eq + 1);

            // Trim whitespace
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);

            // Remove quotes if present
            if (!value.empty() && value.front() == '"' && value.back() == '"') {
                value = value.substr(1, value.length() - 2);
            }

            if (key == "OPENAI_API_KEY") {
                return value;
            }
        }
    }

    return std::nullopt;
}

std::optional<std::string> GetOpenAIApiKey() {
    // First try environment variable
    const char* envKey = std::getenv("OPENAI_API_KEY");
    if (envKey && *envKey) {
        return std::string(envKey);
    }

    // Then try .env file
    return LoadEnvFile();
}

}  // namespace AppConfig
