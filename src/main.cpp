#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <fstream>

struct DecoAsset {
    std::string partName;
    std::string texturePath;
    std::string colorHex;
    float metallic;
    float roughness;
    std::string accessoryModel;
};

struct DecoTemplate {
    std::string id;
    std::string name;
    std::string styleCategory;
    std::vector<DecoAsset> modifications;
};

class AutoDecoAIMod {
private:
    bool isInitialized = false;
    std::vector<DecoTemplate> templates;
    std::string currentVehicleId;
    
    std::string CallAIDecoGenerator(const std::string& prompt, const std::string& vehicleType) {
        std::cout << "[AI] Procesando prompt: '" << prompt << "' para vehiculo: " << vehicleType << "...\n";
        if (prompt.find("cyber") != std::string::npos || prompt.find("neon") != std::string::npos) {
            return "tpl_cyberpunk_neon";
        } else if (prompt.find("carreras") != std::string::npos || prompt.find("racing") != std::string::npos) {
            return "tpl_pro_racing";
        } else if (prompt.find("retro") != std::string::npos || prompt.find("vintage") != std::string::npos) {
            return "tpl_vintage_retro";
        }
        return "tpl_street_custom";
    }

public:
    AutoDecoAIMod() : isInitialized(false) {}

    bool Initialize() {
        std::cout << "[AutoDecoMod] Inicializando Sistema de Auto Decoracion con IA...\n";
        isInitialized = true;
        return isInitialized;
    }

    void LoadTemplatesFromJSON(const std::string& jsonPath) {
        std::cout << "[AutoDecoMod] Cargando plantillas desde: " << jsonPath << "...\n";
        DecoTemplate t1{"tpl_pro_racing", "Pro Racing Red Bull Inspired", "Racing", {
            {"body", "textures/racing_livery_01.png", "#FF0000", 0.8f, 0.2f, ""},
            {"spoiler", "models/gt_wing.obj", "#111111", 0.9f, 0.1f, "wing_carbon"},
            {"wheels", "textures/rim_gold.png", "#FFD700", 0.95f, 0.15f, "rims_sport_18"}
        }};
        DecoTemplate t2{"tpl_cyberpunk_neon", "Cyberpunk Neon Grid", "Cyberpunk", {
            {"body", "textures/cyber_grid_neon.png", "#0B001A", 0.6f, 0.4f, ""},
            {"underglow", "neon_strip_pink", "#FF007F", 0.1f, 0.5f, "neon_underglow"},
            {"wheels", "textures/rim_neon.png", "#00FFFF", 0.8f, 0.2f, "rims_cyber_turbofan"}
        }};
        templates.push_back(t1);
        templates.push_back(t2);
        std::cout << "[AutoDecoMod] " << templates.size() << " plantillas cargadas con exito.\n";
    }

    bool ApplyTemplate(const std::string& templateId, const std::string& targetVehicle) {
        for (const auto& t : templates) {
            if (t.id == templateId) {
                std::cout << "[AutoDecoMod] Aplicando plantilla '" << t.name << "' al vehiculo " << targetVehicle << "...\n";
                for (const auto& mod : t.modifications) {
                    std::cout << "  -> Modificando [" << mod.partName << "]: Textura=" << mod.texturePath 
                              << ", Color=" << mod.colorHex << ", Metalico=" << mod.metallic << "\n";
                }
                return true;
            }
        }
        std::cerr << "[AutoDecoMod] Error: No se encontro la plantilla ID " << templateId << "\n";
        return false;
    }

    bool ApplyAIDecoration(const std::string& userPrompt, const std::string& targetVehicle) {
        std::cout << "[AutoDecoMod] Generando diseno con IA basado en: \"" << userPrompt << "\"\n";
        std::string selectedTemplateId = CallAIDecoGenerator(userPrompt, targetVehicle);
        return ApplyTemplate(selectedTemplateId, targetVehicle);
    }

    void Shutdown() {
        std::cout << "[AutoDecoMod] Apagando modulo de decoracion.\n";
        isInitialized = false;
    }
};

int main() {
    AutoDecoAIMod mod;
    if (mod.Initialize()) {
        mod.LoadTemplatesFromJSON("mod.json");
        
        std::cout << "\n--- PRUEBA 1: Aplicacion de Plantilla Predisenada ---\n";
        mod.ApplyTemplate("tpl_pro_racing", "Nissan_GT-R_R35");

        std::cout << "\n--- PRUEBA 2: Decoracion Generada por IA ---\n";
        mod.ApplyAIDecoration("Quiero un estilo cyberpunk futurista con luces neon fucsia y azul", "Nissan_GT-R_R35");

        mod.Shutdown();
    }
    return 0;
}
