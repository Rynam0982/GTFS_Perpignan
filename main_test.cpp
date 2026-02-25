#include <iostream>
#include <unordered_map>
#include <set>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream>  // <-- Pour écrire dans un fichier
#include "./include/database-handler.h"
#include "./include/graph.h"

std::vector<std::string> getRandomStations(const std::vector<std::string>& stationIDs, int n, const std::set<std::string>& exclude = {}) {
    std::vector<std::string> filtered;
    for (const auto& id : stationIDs) {
        if (exclude.find(id) == exclude.end()) {
            filtered.push_back(id);
        }
    }
    std::random_shuffle(filtered.begin(), filtered.end());
    filtered.resize(std::min(n, (int)filtered.size()));
    return filtered;
}

int main() {
    DatabaseHandler dbPath("database/tras.db");
    auto stations = dbPath.loadStations();

    if (stations.empty()) {
        std::cerr << "Erreur : aucun station chargée depuis la base de données." << std::endl;
        return 1;
    }

    std::ofstream output("resultat.txt");  // <-- Création du fichier de sortie
    if (!output) {
        std::cerr << "Erreur : impossible de créer le fichier resultat.txt" << std::endl;
        return 1;
    }

    output << "Nombre total de stations chargées : " << stations.size() << "\n";

    std::srand(std::time(nullptr));
    std::vector<std::string> stationIDs;
    for (const auto& pair : stations) {
        stationIDs.push_back(pair.first);
    }

    for (int i = 1; i <= 50; ++i) {
        std::string depart, arrivee;
        std::vector<std::string> intermediaires, aEviter;

        do {
            depart = stationIDs[rand() % stationIDs.size()];
            arrivee = stationIDs[rand() % stationIDs.size()];
        } while (depart == arrivee);

        std::set<std::string> exclude = { depart, arrivee };

        int nbInterm = rand() % 3;
        intermediaires = getRandomStations(stationIDs, nbInterm, exclude);
        exclude.insert(intermediaires.begin(), intermediaires.end());

        int nbAvoid = rand() % 3;
        aEviter = getRandomStations(stationIDs, nbAvoid, exclude);

        auto grapheModifie = GraphProcessor::createModifiedGraph(stations, std::set<std::string>(aEviter.begin(), aEviter.end()));
        auto chemin = GraphProcessor::findPathWithIntermediates(grapheModifie, depart, arrivee, intermediaires);

        output << "\n[Test " << i << "]\nDépart : " << stations[depart].name
               << "\nArrivée : " << stations[arrivee].name << "\n";

        if (!intermediaires.empty()) {
            output << "Intermédiaires : ";
            for (const auto& s : intermediaires) output << stations[s].name << " ";
            output << "\n";
        }

        if (!aEviter.empty()) {
            output << "Stations à éviter : ";
            for (const auto& s : aEviter) output << stations[s].name << " ";
            output << "\n";
        }

        if (chemin.empty()) {
            output << ">> Aucun chemin trouvé.\n";
        } else {
            output << ">> Chemin trouvé (" << chemin.size() << " étapes) :\n";
            for (const auto& step : chemin) {
                output << " - " << stations[step.first].name << " (Ligne: " << step.second << ")\n";
            }
        }
    }

    output.close();  // <-- Fermer le fichier
    return 0;
}
