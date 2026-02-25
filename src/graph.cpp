#include "../include/graph.h"
#include <algorithm>



#include <queue>



// Fonction pour trouver le chemin d'une station start vers une station end
// en minimisant le nombre de changements de ligne.
std::vector<std::pair<std::string, std::string>> GraphProcessor::findPath(
    const std::unordered_map<std::string, Station>& graph,
    const std::string& start,
    const std::string& end
) {
    // Structure représentant l'état courant dans l'algorithme.
    struct State {
        std::string node;  // Station actuelle
        int lineChanges;   // Nombre de changements de ligne effectués jusque-là
        std::string prevLine;  // Ligne empruntée avant d'arriver ici
        std::vector<std::pair<std::string, std::string>> path;  // Chemin complet jusqu'ici

        // On définit l'opérateur '>' pour que la priority_queue trie les états
        // en priorité sur le plus petit nombre de changements de ligne.
        bool operator>(const State& other) const {
            return lineChanges > other.lineChanges;
        }
    };

    // Priority queue (min-heap) qui garde les états à explorer,
    // triés par le nombre de changements de ligne (les plus petits en premier).
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

    // Ensemble pour marquer les stations déjà visitées sur une ligne donnée.
    std::set<std::pair<std::string, std::string>> visited;

    // On commence avec l'état initial : station de départ, 0 changement, pas de ligne précédente,
    // et le chemin qui contient juste la station de départ.
    pq.push({start, 0, "", {{start, ""}}});

    // Tant qu'il reste des états à explorer dans la queue.
    while (!pq.empty()) {
        // On récupère l'état avec le plus petit nombre de changements de ligne.
        State current = pq.top(); 
        pq.pop();

        // Si on est arrivé à la station d'arrivée, on retourne le chemin trouvé.
        if (current.node == end) {
            return current.path;
        }

        // Si on a déjà visité cette station avec cette ligne, on saute.
        if (visited.count({current.node, current.prevLine})) {
            continue;
        }

        // Sinon, on marque comme visité.
        visited.insert({current.node, current.prevLine});

        // Vérifie que la station actuelle existe bien dans le graphe.
        if (graph.count(current.node)) {
            // Pour chaque voisin de la station actuelle.
            for (const auto& neighborObj : graph.at(current.node).neighbors) {
                const std::string& neighbor = neighborObj.neighbor;  // id du voisin
                const std::string& line = neighborObj.ligne;         // Ligne pour aller vers ce voisin

                // On initialise le nombre de changements à l'actuel.
                int newLineChanges = current.lineChanges;

                // Si on change de ligne par rapport à l'étape précédente, on incrémente.
                if (current.prevLine != "" && line != current.prevLine) {
                    newLineChanges++;
                }

                // On construit un nouveau chemin en ajoutant ce voisin.
                auto newPath = current.path;
                newPath.push_back({neighbor, line});

                // On ajoute le nouvel état à la queue pour exploration future.
                pq.push({neighbor, newLineChanges, line, newPath});
            }
        }
    }

    // Si aucun chemin n'est trouvé, on retourne un chemin vide.
    return {};
}



std::unordered_map<std::string, Station> GraphProcessor::createModifiedGraph(
    const std::unordered_map<std::string, Station>& originalGraph,
    const std::set<std::string>& stationsToAvoid
) {
    auto modifiedGraph = originalGraph;
    
    // Supprimer les stations à éviter
    for (const auto& station : stationsToAvoid) {
        modifiedGraph.erase(station);
    }
    
    // Supprimer les références aux stations évitées dans les listes de voisins
    for (auto& [id, station] : modifiedGraph) {
        auto& neighbors = station.neighbors;
        neighbors.erase(
            std::remove_if(neighbors.begin(), neighbors.end(),
                        [&stationsToAvoid](const neighb& n) { 
                            return stationsToAvoid.count(n.neighbor) > 0; 
                        }),
            neighbors.end()
        );
    }
    
    return modifiedGraph;
}

std::vector<std::pair<std::string, std::string>> GraphProcessor::findPathWithIntermediates(
    const std::unordered_map<std::string, Station>& graph,
    const std::string& start,
    const std::string& end,
    const std::vector<std::string>& intermediates
) {
    std::vector<std::pair<std::string, std::string>> fullPath;
    std::string current = start;
    
    // Créer une copie du vecteur avec la destination finale
    std::vector<std::string> waypoints = intermediates;
    waypoints.push_back(end);
    
    for (const auto& target : waypoints) {
        auto partialPath = findPath(graph, current, target);
        
        if (partialPath.empty()) {
            // Aucun chemin trouvé pour cette section
            return {};
        }
        
        // Éviter de dupliquer la station de départ si ce n'est pas la première section
        if (!fullPath.empty()) {
            partialPath.erase(partialPath.begin());
        }
        
        // Ajouter cette section au chemin complet
        fullPath.insert(fullPath.end(), partialPath.begin(), partialPath.end());
        
        // La station cible devient le nouveau point de départ pour la prochaine section
        current = target;
    }
    
    return fullPath;
}
