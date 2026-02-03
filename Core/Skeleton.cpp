/**
 * @file Skeleton.cpp
 * @brief Implémentation de la structure de squelette
 */

#include "Skeleton.hpp"

namespace Core {

Skeleton::Skeleton(const std::string& name)
    : m_Name(name)
    , m_Position(0.0f, 0.0f)
{}

void Skeleton::AddChain(const std::string& name, const Chain& chain) {
    m_Chains[name] = chain;
}

Chain* Skeleton::GetChain(const std::string& name) {
    auto it = m_Chains.find(name);
    if (it != m_Chains.end()) {
        return &it->second;
    }
    return nullptr;
}

const Chain* Skeleton::GetChain(const std::string& name) const {
    auto it = m_Chains.find(name);
    if (it != m_Chains.end()) {
        return &it->second;
    }
    return nullptr;
}

void Skeleton::RemoveChain(const std::string& name) {
    m_Chains.erase(name);
}

void Skeleton::SetPosition(const glm::vec2& position) {
    glm::vec2 delta = position - m_Position;
    m_Position = position;
    
    // Déplacer toutes les chaînes
    for (auto& pair : m_Chains) {
        glm::vec2 basePos = pair.second.GetBasePosition();
        pair.second.SetBasePosition(basePos + delta);
    }
}

void Skeleton::Reset() {
    for (auto& pair : m_Chains) {
        pair.second.Reset();
    }
}

} // namespace Core