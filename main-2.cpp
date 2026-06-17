#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <cctype>

using namespace std;

struct Player {
    int id;
    string name;
    string team;
    int games;
    double points;
    double assists;
    double rebounds;
};

const string DATA_FILE = "zaidejai.txt";
const string REPORT_FILE = "ataskaita.txt";

// ---------- Pagalbines funkcijos ----------

vector<string> splitLine(const string& line, char delimiter) {
    vector<string> parts;
    string part;
    stringstream ss(line);

    while (getline(ss, part, delimiter)) {
        parts.push_back(part);
    }

    return parts;
}

string toLowerText(string text) {
    for (char& c : text) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

int readInt(const string& message, int minValue = numeric_limits<int>::min()) {
    int value;

    while (true) {
        cout << message;
        if (cin >> value && value >= minValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Neteisinga ivestis. Bandykite dar karta.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& message, double minValue = 0.0) {
    double value;

    while (true) {
        cout << message;
        if (cin >> value && value >= minValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Neteisinga ivestis. Bandykite dar karta.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& message) {
    string text;

    while (true) {
        cout << message;
        getline(cin, text);

        if (!text.empty()) {
            return text;
        }

        cout << "Reiksme negali buti tuscia.\n";
    }
}

double pointsPerGame(const Player& player) {
    if (player.games == 0) {
        return 0.0;
    }
    return player.points / player.games;
}

int findPlayerIndexById(const vector<Player>& players, int id) {
    for (int i = 0; i < static_cast<int>(players.size()); i++) {
        if (players[i].id == id) {
            return i;
        }
    }
    return -1;
}

int getNextId(const vector<Player>& players) {
    int maxId = 0;

    for (const Player& player : players) {
        if (player.id > maxId) {
            maxId = player.id;
        }
    }

    return maxId + 1;
}

// ---------- Failu funkcijos ----------

vector<Player> loadPlayersFromFile(const string& fileName) {
    vector<Player> players;
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Nepavyko atidaryti duomenu failo: " << fileName << "\n";
        return players;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        vector<string> parts = splitLine(line, ';');

        if (parts.size() == 7) {
            Player player;
            player.id = stoi(parts[0]);
            player.name = parts[1];
            player.team = parts[2];
            player.games = stoi(parts[3]);
            player.points = stod(parts[4]);
            player.assists = stod(parts[5]);
            player.rebounds = stod(parts[6]);
            players.push_back(player);
        }
    }

    file.close();
    return players;
}

bool savePlayersToFile(const vector<Player>& players, const string& fileName) {
    ofstream file(fileName);

    if (!file.is_open()) {
        cout << "Nepavyko irasyti duomenu i faila: " << fileName << "\n";
        return false;
    }

    for (const Player& player : players) {
        file << player.id << ";"
             << player.name << ";"
             << player.team << ";"
             << player.games << ";"
             << player.points << ";"
             << player.assists << ";"
             << player.rebounds << "\n";
    }

    file.close();
    return true;
}

// ---------- Isvedimo funkcijos ----------

void printHeader() {
    cout << left
         << setw(5) << "ID"
         << setw(24) << "Vardas"
         << setw(18) << "Komanda"
         << setw(10) << "Rungt."
         << setw(10) << "Taskai"
         << setw(10) << "Rez.p."
         << setw(10) << "Atk.k."
         << setw(10) << "T/R"
         << "\n";

    cout << string(97, '-') << "\n";
}

void printPlayer(const Player& player) {
    cout << left
         << setw(5) << player.id
         << setw(24) << player.name
         << setw(18) << player.team
         << setw(10) << player.games
         << setw(10) << fixed << setprecision(1) << player.points
         << setw(10) << player.assists
         << setw(10) << player.rebounds
         << setw(10) << fixed << setprecision(2) << pointsPerGame(player)
         << "\n";
}

void showAllPlayers(const vector<Player>& players) {
    if (players.empty()) {
        cout << "Irasu nera.\n";
        return;
    }

    printHeader();
    for (const Player& player : players) {
        printPlayer(player);
    }
}

void showPlayerById(const vector<Player>& players) {
    int id = readInt("Iveskite zaidejo ID: ", 1);
    int index = findPlayerIndexById(players, id);

    if (index == -1) {
        cout << "Zaidejas su tokiu ID nerastas.\n";
        return;
    }

    printHeader();
    printPlayer(players[index]);
}

// ---------- CRUD funkcijos ----------

void addPlayer(vector<Player>& players) {
    Player player;

    player.id = getNextId(players);
    cout << "Naujo zaidejo ID bus: " << player.id << "\n";

    player.name = readText("Iveskite zaidejo varda ir pavarde: ");
    player.team = readText("Iveskite komandos pavadinima: ");
    player.games = readInt("Iveskite suzaistu rungtyniu skaiciu: ", 0);
    player.points = readDouble("Iveskite pelnytus taskus is viso: ", 0.0);
    player.assists = readDouble("Iveskite rezultatyvius perdavimus is viso: ", 0.0);
    player.rebounds = readDouble("Iveskite atkovotus kamuolius is viso: ", 0.0);

    players.push_back(player);
    savePlayersToFile(players, DATA_FILE);

    cout << "Zaidejas sekmingai pridetas ir duomenys issaugoti faile.\n";
}

void updatePlayer(vector<Player>& players) {
    int id = readInt("Iveskite redaguojamo zaidejo ID: ", 1);
    int index = findPlayerIndexById(players, id);

    if (index == -1) {
        cout << "Zaidejas su tokiu ID nerastas.\n";
        return;
    }

    cout << "Dabartiniai duomenys:\n";
    printHeader();
    printPlayer(players[index]);

    cout << "\nIveskite naujus duomenis.\n";
    players[index].name = readText("Naujas vardas ir pavarde: ");
    players[index].team = readText("Nauja komanda: ");
    players[index].games = readInt("Naujas rungtyniu skaicius: ", 0);
    players[index].points = readDouble("Naujas tasku skaicius is viso: ", 0.0);
    players[index].assists = readDouble("Naujas rezultatyviu perdavimu skaicius is viso: ", 0.0);
    players[index].rebounds = readDouble("Naujas atkovotu kamuoliu skaicius is viso: ", 0.0);

    savePlayersToFile(players, DATA_FILE);
    cout << "Zaidejo duomenys atnaujinti ir issaugoti faile.\n";
}

void deletePlayer(vector<Player>& players) {
    int id = readInt("Iveskite salinamo zaidejo ID: ", 1);
    int index = findPlayerIndexById(players, id);

    if (index == -1) {
        cout << "Zaidejas su tokiu ID nerastas.\n";
        return;
    }

    players.erase(players.begin() + index);
    savePlayersToFile(players, DATA_FILE);

    cout << "Zaidejas pasalintas ir duomenys issaugoti faile.\n";
}

// ---------- Papildomos funkcijos ----------

void searchByName(const vector<Player>& players) {
    string keyword = readText("Iveskite vardo arba pavardes fragmenta: ");
    string lowerKeyword = toLowerText(keyword);
    bool found = false;

    printHeader();
    for (const Player& player : players) {
        if (toLowerText(player.name).find(lowerKeyword) != string::npos) {
            printPlayer(player);
            found = true;
        }
    }

    if (!found) {
        cout << "Pagal pateikta paieska zaideju nerasta.\n";
    }
}

void filterByTeam(const vector<Player>& players) {
    string team = readText("Iveskite komandos pavadinima: ");
    string lowerTeam = toLowerText(team);
    bool found = false;

    printHeader();
    for (const Player& player : players) {
        if (toLowerText(player.team) == lowerTeam) {
            printPlayer(player);
            found = true;
        }
    }

    if (!found) {
        cout << "Tokios komandos zaideju nerasta.\n";
    }
}

void showSortedByPointsPerGame(vector<Player> players) {
    sort(players.begin(), players.end(), [](const Player& a, const Player& b) {
        return pointsPerGame(a) > pointsPerGame(b);
    });

    cout << "Zaidejai surikiuoti pagal tasku vidurki per rungtynes:\n";
    showAllPlayers(players);
}

void showStatistics(const vector<Player>& players) {
    if (players.empty()) {
        cout << "Statistikos apskaiciuoti negalima, nes irasu nera.\n";
        return;
    }

    double totalPoints = 0;
    double totalAssists = 0;
    double totalRebounds = 0;
    int totalGames = 0;
    int bestScorerIndex = 0;
    int bestRebounderIndex = 0;

    for (int i = 0; i < static_cast<int>(players.size()); i++) {
        totalPoints += players[i].points;
        totalAssists += players[i].assists;
        totalRebounds += players[i].rebounds;
        totalGames += players[i].games;

        if (pointsPerGame(players[i]) > pointsPerGame(players[bestScorerIndex])) {
            bestScorerIndex = i;
        }

        if (players[i].rebounds > players[bestRebounderIndex].rebounds) {
            bestRebounderIndex = i;
        }
    }

    cout << fixed << setprecision(2);
    cout << "Irasu skaicius: " << players.size() << "\n";
    cout << "Bendras rungtyniu skaicius: " << totalGames << "\n";
    cout << "Bendras tasku skaicius: " << totalPoints << "\n";
    cout << "Vidutiniskai tasku vienam zaidejui: " << totalPoints / players.size() << "\n";
    cout << "Vidutiniskai rezultatyviu perdavimu vienam zaidejui: " << totalAssists / players.size() << "\n";
    cout << "Vidutiniskai atkovotu kamuoliu vienam zaidejui: " << totalRebounds / players.size() << "\n";
    cout << "Geriausias tasku vidurkis: " << players[bestScorerIndex].name
         << " (" << pointsPerGame(players[bestScorerIndex]) << " t/r)\n";
    cout << "Daugiausia atkovotu kamuoliu: " << players[bestRebounderIndex].name
         << " (" << players[bestRebounderIndex].rebounds << ")\n";
}

void generateReport(const vector<Player>& players) {
    ofstream file(REPORT_FILE);

    if (!file.is_open()) {
        cout << "Nepavyko sukurti ataskaitos failo.\n";
        return;
    }

    file << "Krepsinio zaideju statistikos ataskaita\n";
    file << "=====================================\n\n";

    if (players.empty()) {
        file << "Irasu nera.\n";
        file.close();
        cout << "Ataskaita sukurta faile: " << REPORT_FILE << "\n";
        return;
    }

    double totalPoints = 0;
    int bestScorerIndex = 0;

    for (int i = 0; i < static_cast<int>(players.size()); i++) {
        totalPoints += players[i].points;
        if (pointsPerGame(players[i]) > pointsPerGame(players[bestScorerIndex])) {
            bestScorerIndex = i;
        }
    }

    file << "Irasu skaicius: " << players.size() << "\n";
    file << fixed << setprecision(2);
    file << "Vidutiniskai tasku vienam zaidejui: " << totalPoints / players.size() << "\n";
    file << "Geriausias tasku vidurkis: " << players[bestScorerIndex].name
         << " (" << pointsPerGame(players[bestScorerIndex]) << " t/r)\n\n";

    file << "Visi zaidejai:\n";
    for (const Player& player : players) {
        file << player.id << ";"
             << player.name << ";"
             << player.team << ";"
             << player.games << ";"
             << player.points << ";"
             << player.assists << ";"
             << player.rebounds << ";"
             << pointsPerGame(player) << "\n";
    }

    file.close();
    cout << "Ataskaita sukurta faile: " << REPORT_FILE << "\n";
}

// ---------- Meniu ----------

void showMenu() {
    cout << "\n===== KREPSINIO ZAIDEJU STATISTIKOS SISTEMA =====\n";
    cout << "1. Perziureti visus zaidejus\n";
    cout << "2. Perziureti viena zaideja pagal ID\n";
    cout << "3. Prideti nauja zaideja\n";
    cout << "4. Redaguoti zaideja\n";
    cout << "5. Pasalinti zaideja\n";
    cout << "6. Paieska pagal varda arba pavarde\n";
    cout << "7. Filtravimas pagal komanda\n";
    cout << "8. Rikiavimas pagal tasku vidurki\n";
    cout << "9. Statistikos skaiciavimas\n";
    cout << "10. Sugeneruoti ataskaita i faila\n";
    cout << "11. Issaugoti duomenis\n";
    cout << "0. Baigti darba\n";
    cout << "Pasirinkite veiksma: ";
}

int main() {
    vector<Player> players = loadPlayersFromFile(DATA_FILE);
    int choice;

    cout << "Nuskaityta irasu: " << players.size() << "\n";

    do {
        showMenu();

        if (!(cin >> choice)) {
            cout << "Neteisinga ivestis. Iveskite skaiciu.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                showAllPlayers(players);
                break;
            case 2:
                showPlayerById(players);
                break;
            case 3:
                addPlayer(players);
                break;
            case 4:
                updatePlayer(players);
                break;
            case 5:
                deletePlayer(players);
                break;
            case 6:
                searchByName(players);
                break;
            case 7:
                filterByTeam(players);
                break;
            case 8:
                showSortedByPointsPerGame(players);
                break;
            case 9:
                showStatistics(players);
                break;
            case 10:
                generateReport(players);
                break;
            case 11:
                if (savePlayersToFile(players, DATA_FILE)) {
                    cout << "Duomenys issaugoti faile: " << DATA_FILE << "\n";
                }
                break;
            case 0:
                savePlayersToFile(players, DATA_FILE);
                cout << "Programa baigta. Duomenys issaugoti.\n";
                break;
            default:
                cout << "Tokio meniu punkto nera. Bandykite dar karta.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
