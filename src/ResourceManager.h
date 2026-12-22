#pragma once

#include <filesystem>
#include <functional>
#include <optional>
#include <raylib.h>
#include <string>
#include <unordered_map>

class ResourceManager
{
public:
    static ResourceManager& Get()
    {
        static ResourceManager instance{};
        return instance;
    }

    void LoadAll(const std::filesystem::path& root);
    
    std::optional<std::reference_wrapper<const Texture2D>> GetTexture(const std::string& key) const
    {
        if (m_Textures.contains(key))
        {
            return m_Textures.at(key);
        }

        return std::nullopt;
    }
private:
    std::unordered_map<std::string, Texture2D> m_Textures{};
};