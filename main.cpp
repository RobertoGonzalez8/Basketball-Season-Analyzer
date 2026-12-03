// Basketball Season Stats Analyzer

#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
#include <cstdlib>
using namespace std;

// Program capacity
const int MAX_PLAYERS = 20;
const int MAX_GAMES = 100;

// Read a complete line and reject invalid whole numbers.
int readInt(string prompt, int minimum, int maximum)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            cout << "\nInput ended." << endl;
            exit(0);
        }

        istringstream input(line);
        int value;
        char extra;

        if (input >> value && !(input >> extra) &&
            value >= minimum && value <= maximum)
        {
            return value;
        }

        cout << "Invalid input. Enter a whole number from "
             << minimum << " to " << maximum << "." << endl;
    }
}

// Minutes may contain a decimal value.
double readMinutes()
{
    while (true)
    {
        cout << "Minutes played: ";
        string line;
        if (!getline(cin, line))
        {
            cout << "\nInput ended." << endl;
            exit(0);
        }
        istringstream input(line);
        double value;
        char extra;
        if (input >> value && !(input >> extra) &&
            value >= 0 && value <= 1000)
        {
            return value;
        }
        cout << "Invalid minutes. Enter a number from 0 to 1000." << endl;
    }
}

// Function to display the main menu
void displayMenu()
{
    cout << "\n====================================" << endl;
    cout << "    BASKETBALL SEASON ANALYZER" << endl;
    cout << "====================================" << endl;

    cout << "1. Register a player" << endl;
    cout << "2. Display team roster" << endl;
    cout << "3. Record player game statistics" << endl;
    cout << "4. View player game history" << endl;
    cout << "5. Analyze player season statistics" << endl;
    cout << "6. Analyze custom game range" << endl;
    cout << "7. Compare players" << endl;
    cout << "8. View team statistics" << endl;
    cout << "9. Exit program" << endl;
}

void registerPlayer(string playerNames[], int playerCount)
{
    cout << "\nEnter player's full name: ";
    while (true)
    {
        if (!getline(cin, playerNames[playerCount]))
            exit(0);
        if (playerNames[playerCount].find_first_not_of(" \t\r") != string::npos)
            break;
        cout << "Name cannot be empty. Enter player's full name: ";
    }

    cout << playerNames[playerCount]
         << " successfully registered!" << endl;
}

void displayRoster(string playerNames[], int playerCount)
{
    cout << "\n========== TEAM ROSTER ==========" << endl;

    if (playerCount == 0)
    {
        cout << "No players registered yet." << endl;
    }
    else
    {
        for (int i = 0; i < playerCount; i++)
        {
            cout << i + 1 << ". " << playerNames[i] << endl;
        }
    }

    cout << "\nRegistered players: " << playerCount << "/20" << endl;
}

int selectPlayer(string playerNames[], int playerCount)
{
    if (playerCount == 0)
    {
        cout << "\nNo players registered yet." << endl;
        return -1;
    }

    displayRoster(playerNames, playerCount);

    int selection = readInt("\nSelect player number: ", 1, playerCount);

    return selection - 1;
}

void recordGameStats(
    string playerNames[], int playerCount,
    bool gameRecorded[][MAX_GAMES],
    double minutesPlayed[][MAX_GAMES],
    int points[][MAX_GAMES],
    int rebounds[][MAX_GAMES],
    int assists[][MAX_GAMES],
    int steals[][MAX_GAMES],
    int blocks[][MAX_GAMES],
    int fouls[][MAX_GAMES],
    int turnovers[][MAX_GAMES],
    int fieldGoalsMade[][MAX_GAMES],
    int fieldGoalsAttempted[][MAX_GAMES],
    int threePointersMade[][MAX_GAMES],
    int threePointersAttempted[][MAX_GAMES],
    int freeThrowsMade[][MAX_GAMES],
    int freeThrowsAttempted[][MAX_GAMES])
{
    int player = selectPlayer(playerNames, playerCount);

    if (player == -1)
    {
        return;
    }

    int game = readInt("\nEnter game number (1-100): ", 1, MAX_GAMES);

    // Convert game number to array index
    game--;

    // Prevent duplicate game entries
    if (gameRecorded[player][game])
    {
        cout << "Statistics already recorded for this game."
             << endl;
        return;
    }

    cout << "\nRecording statistics for "
         << playerNames[player]
         << " - Game " << game + 1 << endl;

    // General statistics
    cout << "\n--- GENERAL STATISTICS ---" << endl;

    minutesPlayed[player][game] = readMinutes();
    rebounds[player][game] = readInt("Rebounds: ", 0, 1000);
    assists[player][game] = readInt("Assists: ", 0, 1000);
    steals[player][game] = readInt("Steals: ", 0, 1000);
    blocks[player][game] = readInt("Blocks: ", 0, 1000);
    fouls[player][game] = readInt("Personal fouls: ", 0, 1000);
    turnovers[player][game] = readInt("Turnovers: ", 0, 1000);

    // Shooting statistics (field goals include three-pointers)
    cout << "\n--- SHOOTING STATISTICS ---" << endl;

    fieldGoalsMade[player][game] = readInt("Field goals made: ", 0, 1000);
    fieldGoalsAttempted[player][game] = readInt("Field goals attempted: ",
                                                fieldGoalsMade[player][game], 1000);

    threePointersMade[player][game] = readInt("Three-pointers made: ",
                                              0, fieldGoalsMade[player][game]);

    // Three-point misses cannot exceed total field-goal misses.
    int maxThreeAttempts = threePointersMade[player][game] + fieldGoalsAttempted[player][game] - fieldGoalsMade[player][game];

    threePointersAttempted[player][game] = readInt("Three-pointers attempted: ",
                                                   threePointersMade[player][game], maxThreeAttempts);

    freeThrowsMade[player][game] = readInt("Free throws made: ", 0, 1000);
    freeThrowsAttempted[player][game] = readInt("Free throws attempted: ",
                                                freeThrowsMade[player][game], 1000);

    // Automatically calculate points from made shots.
    points[player][game] = 2 * fieldGoalsMade[player][game] + threePointersMade[player][game] + freeThrowsMade[player][game];

    cout << "\nCalculated points: " << points[player][game] << endl;

    // Mark game as recorded
    gameRecorded[player][game] = true;

    cout << "\nGame statistics successfully recorded!"
         << endl;
}

void displayGameHistory(
    string playerNames[], int playerCount,
    bool gameRecorded[][MAX_GAMES],
    double minutesPlayed[][MAX_GAMES],
    int points[][MAX_GAMES],
    int rebounds[][MAX_GAMES],
    int assists[][MAX_GAMES],
    int steals[][MAX_GAMES],
    int blocks[][MAX_GAMES],
    int fouls[][MAX_GAMES],
    int turnovers[][MAX_GAMES],
    int fieldGoalsMade[][MAX_GAMES],
    int fieldGoalsAttempted[][MAX_GAMES],
    int threePointersMade[][MAX_GAMES],
    int threePointersAttempted[][MAX_GAMES],
    int freeThrowsMade[][MAX_GAMES],
    int freeThrowsAttempted[][MAX_GAMES])
{
    int player = selectPlayer(playerNames, playerCount);

    if (player == -1)
    {
        return;
    }

    int gamesPlayed = 0;

    cout << "\n========== PLAYER GAME HISTORY ==========" << endl;
    cout << "Player: " << playerNames[player] << endl;
    cout << endl;

    // Display column headings
    cout << left
         << setw(6) << "GAME"
         << setw(7) << "MIN"
         << setw(6) << "PTS"
         << setw(6) << "REB"
         << setw(6) << "AST"
         << setw(6) << "STL"
         << setw(6) << "BLK"
         << setw(6) << "PF"
         << setw(6) << "TO"
         << setw(6) << "FGM"
         << setw(6) << "FGA"
         << setw(6) << "3PM"
         << setw(6) << "3PA"
         << setw(6) << "FTM"
         << setw(6) << "FTA"
         << endl;

    cout << string(91, '-') << endl;

    // Search through all possible games
    for (int game = 0; game < MAX_GAMES; game++)
    {
        if (gameRecorded[player][game])
        {
            cout << left
                 << setw(6) << game + 1
                 << setw(7) << fixed << setprecision(1)
                 << minutesPlayed[player][game]
                 << setw(6) << points[player][game]
                 << setw(6) << rebounds[player][game]
                 << setw(6) << assists[player][game]
                 << setw(6) << steals[player][game]
                 << setw(6) << blocks[player][game]
                 << setw(6) << fouls[player][game]
                 << setw(6) << turnovers[player][game]
                 << setw(6) << fieldGoalsMade[player][game]
                 << setw(6) << fieldGoalsAttempted[player][game]
                 << setw(6) << threePointersMade[player][game]
                 << setw(6) << threePointersAttempted[player][game]
                 << setw(6) << freeThrowsMade[player][game]
                 << setw(6) << freeThrowsAttempted[player][game]
                 << endl;

            gamesPlayed++;
        }
    }

    cout << string(91, '-') << endl;

    if (gamesPlayed == 0)
    {
        cout << "No game statistics recorded yet." << endl;
    }

    cout << "\nTotal games played: " << gamesPlayed << endl;
}

// Display a cumulative total and its per-game average.
void displayStat(string label, double total, int gamesPlayed)
{
    cout << left << setw(26) << label
         << right << setw(12) << total
         << setw(14) << total / gamesPlayed << endl;
}

// Shared statistical formulas. Call calculateRatio only with a positive denominator.
double calculateRatio(double numerator, double denominator, bool percentage)
{
    return (percentage ? 100.0 : 1.0) * numerator / denominator;
}

int calculateTwoPointCount(int fieldGoals, int threePointers)
{
    return fieldGoals - threePointers;
}

double calculateEffectiveFieldGoals(int fieldGoalsMade, int threePointersMade)
{
    return fieldGoalsMade + 0.5 * threePointersMade;
}

double calculateTrueShootingDenominator(int fieldGoalsAttempted, int freeThrowsAttempted)
{
    return 2.0 * (fieldGoalsAttempted + 0.44 * freeThrowsAttempted);
}

// Display shooting percentages without dividing by zero.
void displayPercentage(string label, double numerator, double denominator)
{
    cout << left << setw(26) << label;
    if (denominator > 0)
        cout << calculateRatio(numerator, denominator, true) << "%" << endl;
    else
        cout << "N/A" << endl;
}

// Analyze either the entire season or an inclusive range of team games.
void analyzePlayerStats(
    string playerNames[], int playerCount,
    bool gameRecorded[][MAX_GAMES],
    double minutesPlayed[][MAX_GAMES],
    int points[][MAX_GAMES],
    int rebounds[][MAX_GAMES],
    int assists[][MAX_GAMES],
    int steals[][MAX_GAMES],
    int blocks[][MAX_GAMES],
    int fouls[][MAX_GAMES],
    int turnovers[][MAX_GAMES],
    int fieldGoalsMade[][MAX_GAMES],
    int fieldGoalsAttempted[][MAX_GAMES],
    int threePointersMade[][MAX_GAMES],
    int threePointersAttempted[][MAX_GAMES],
    int freeThrowsMade[][MAX_GAMES],
    int freeThrowsAttempted[][MAX_GAMES],
    bool customRange)
{
    int player = selectPlayer(playerNames, playerCount);
    if (player == -1)
        return;

    int firstGame = 1;
    int lastGame = MAX_GAMES;
    if (customRange)
    {
        firstGame = readInt("Starting game: ", 1, MAX_GAMES);
        lastGame = readInt("Ending game: ", firstGame, MAX_GAMES);
    }

    int gamesPlayed = 0;
    double totalMinutesPlayed = 0;
    int totalPoints = 0;
    int totalRebounds = 0;
    int totalAssists = 0;
    int totalSteals = 0;
    int totalBlocks = 0;
    int totalFouls = 0;
    int totalTurnovers = 0;
    int totalFieldGoalsMade = 0;
    int totalFieldGoalsAttempted = 0;
    int totalThreePointersMade = 0;
    int totalThreePointersAttempted = 0;
    int totalFreeThrowsMade = 0;
    int totalFreeThrowsAttempted = 0;

    // Convert the user-facing game numbers to zero-based indexes.
    for (int game = firstGame - 1; game < lastGame; game++)
    {
        if (gameRecorded[player][game])
        {
            gamesPlayed++;
            totalMinutesPlayed += minutesPlayed[player][game];
            totalPoints += points[player][game];
            totalRebounds += rebounds[player][game];
            totalAssists += assists[player][game];
            totalSteals += steals[player][game];
            totalBlocks += blocks[player][game];
            totalFouls += fouls[player][game];
            totalTurnovers += turnovers[player][game];
            totalFieldGoalsMade += fieldGoalsMade[player][game];
            totalFieldGoalsAttempted += fieldGoalsAttempted[player][game];
            totalThreePointersMade += threePointersMade[player][game];
            totalThreePointersAttempted += threePointersAttempted[player][game];
            totalFreeThrowsMade += freeThrowsMade[player][game];
            totalFreeThrowsAttempted += freeThrowsAttempted[player][game];
        }
    }

    cout << "\n========== PLAYER STATISTICS ==========" << endl;
    cout << "Player: " << playerNames[player] << endl;
    if (customRange)
        cout << "Game range: " << firstGame << "-" << lastGame << endl;
    else
        cout << "Entire season (all recorded games)" << endl;
    cout << "Games played (recorded): " << gamesPlayed << endl;

    if (gamesPlayed == 0)
    {
        cout << "No game statistics recorded in this range." << endl;
        return;
    }

    cout << fixed << setprecision(2);
    cout << left << setw(26) << "STATISTIC"
         << right << setw(12) << "TOTAL" << setw(14) << "PER GAME" << endl;
    cout << string(52, '-') << endl;
    displayStat("Minutes", totalMinutesPlayed, gamesPlayed);
    displayStat("Points", totalPoints, gamesPlayed);
    displayStat("Rebounds", totalRebounds, gamesPlayed);
    displayStat("Assists", totalAssists, gamesPlayed);
    displayStat("Steals", totalSteals, gamesPlayed);
    displayStat("Blocks", totalBlocks, gamesPlayed);
    displayStat("Personal fouls", totalFouls, gamesPlayed);
    displayStat("Turnovers", totalTurnovers, gamesPlayed);
    displayStat("Field goals made", totalFieldGoalsMade, gamesPlayed);
    displayStat("Field goals attempted", totalFieldGoalsAttempted, gamesPlayed);
    displayStat("Three-pointers made", totalThreePointersMade, gamesPlayed);
    displayStat("Three-pointers attempted", totalThreePointersAttempted, gamesPlayed);
    displayStat("Free throws made", totalFreeThrowsMade, gamesPlayed);
    displayStat("Free throws attempted", totalFreeThrowsAttempted, gamesPlayed);

    cout << "\n--- SHOOTING EFFICIENCY ---" << endl;
    displayPercentage("FG%", totalFieldGoalsMade, totalFieldGoalsAttempted);
    displayPercentage("3P%", totalThreePointersMade, totalThreePointersAttempted);
    displayPercentage("FT%", totalFreeThrowsMade, totalFreeThrowsAttempted);
    displayPercentage("2P%", calculateTwoPointCount(totalFieldGoalsMade, totalThreePointersMade),
                      calculateTwoPointCount(totalFieldGoalsAttempted, totalThreePointersAttempted));
    displayPercentage("eFG%", calculateEffectiveFieldGoals(totalFieldGoalsMade, totalThreePointersMade),
                      totalFieldGoalsAttempted);
    displayPercentage("TS% (estimated)", totalPoints,
                      calculateTrueShootingDenominator(totalFieldGoalsAttempted, totalFreeThrowsAttempted));
    cout << left << setw(26) << "Assist/turnover ratio";
    if (totalTurnovers > 0)
        cout << calculateRatio(totalAssists, totalTurnovers, false) << endl;
    else
        cout << "N/A" << endl;
}

// Display per-game averages for two players
void displayComparisonStat(
    string label, double total1, double total2,
    int games1, int games2)
{
    cout << left << setw(26) << label
         << right << setw(15) << total1 / games1
         << setw(15) << total2 / games2 << endl;
}

// Display percentages or ratios for two players
void displayComparisonRatio(
    string label,
    double numerator1, double denominator1,
    double numerator2, double denominator2,
    bool percentage)
{
    cout << left << setw(26) << label << right;

    // First player
    if (denominator1 > 0)
    {
        if (percentage)
        {
            cout << setw(14)
                 << calculateRatio(numerator1, denominator1, true)
                 << "%";
        }
        else
        {
            cout << setw(15)
                 << calculateRatio(numerator1, denominator1, false);
        }
    }
    else
    {
        cout << setw(15) << "N/A";
    }

    // Second player
    if (denominator2 > 0)
    {
        if (percentage)
        {
            cout << setw(14)
                 << calculateRatio(numerator2, denominator2, true)
                 << "%";
        }
        else
        {
            cout << setw(15)
                 << calculateRatio(numerator2, denominator2, false);
        }
    }
    else
    {
        cout << setw(15) << "N/A";
    }

    cout << endl;
}

void comparePlayers(
    string playerNames[], int playerCount,
    bool gameRecorded[][MAX_GAMES],
    double minutesPlayed[][MAX_GAMES],
    int points[][MAX_GAMES],
    int rebounds[][MAX_GAMES],
    int assists[][MAX_GAMES],
    int steals[][MAX_GAMES],
    int blocks[][MAX_GAMES],
    int fouls[][MAX_GAMES],
    int turnovers[][MAX_GAMES],
    int fieldGoalsMade[][MAX_GAMES],
    int fieldGoalsAttempted[][MAX_GAMES],
    int threePointersMade[][MAX_GAMES],
    int threePointersAttempted[][MAX_GAMES],
    int freeThrowsMade[][MAX_GAMES],
    int freeThrowsAttempted[][MAX_GAMES])
{
    // At least two players are required
    if (playerCount < 2)
    {
        cout << "\nAt least two registered players are required."
             << endl;
        return;
    }

    // Select the first player
    cout << "\nSelect the first player:" << endl;

    int player1 = selectPlayer(playerNames, playerCount);

    // Select the second player
    cout << "\nSelect the second player:" << endl;

    int player2 = selectPlayer(playerNames, playerCount);

    // Prevent comparing the same player
    while (player1 == player2)
    {
        cout << "\nYou cannot compare a player against themselves."
             << endl;

        cout << "Please select a different player." << endl;

        player2 = selectPlayer(playerNames, playerCount);
    }

    // Store the indexes of the two selected players
    int selectedPlayers[2] = {player1, player2};

    // Initialize cumulative statistics
    int gamesPlayed[2] = {};
    double totalMinutes[2] = {};
    int totalPoints[2] = {};
    int totalRebounds[2] = {};
    int totalAssists[2] = {};
    int totalSteals[2] = {};
    int totalBlocks[2] = {};
    int totalFouls[2] = {};
    int totalTurnovers[2] = {};

    int totalFGM[2] = {};
    int totalFGA[2] = {};
    int total3PM[2] = {};
    int total3PA[2] = {};
    int totalFTM[2] = {};
    int totalFTA[2] = {};

    // Accumulate statistics for both selected players
    for (int i = 0; i < 2; i++)
    {
        int player = selectedPlayers[i];

        for (int game = 0; game < MAX_GAMES; game++)
        {
            if (gameRecorded[player][game])
            {
                gamesPlayed[i]++;

                totalMinutes[i] += minutesPlayed[player][game];
                totalPoints[i] += points[player][game];
                totalRebounds[i] += rebounds[player][game];
                totalAssists[i] += assists[player][game];
                totalSteals[i] += steals[player][game];
                totalBlocks[i] += blocks[player][game];
                totalFouls[i] += fouls[player][game];
                totalTurnovers[i] += turnovers[player][game];

                totalFGM[i] += fieldGoalsMade[player][game];
                totalFGA[i] += fieldGoalsAttempted[player][game];
                total3PM[i] += threePointersMade[player][game];
                total3PA[i] += threePointersAttempted[player][game];
                totalFTM[i] += freeThrowsMade[player][game];
                totalFTA[i] += freeThrowsAttempted[player][game];
            }
        }
    }
    // Both players must have recorded statistics
    if (gamesPlayed[0] == 0 || gamesPlayed[1] == 0)
    {
        cout << "\nBoth players must have recorded game statistics."
             << endl;
        return;
    }

    cout << "\n========== PLAYER COMPARISON ==========" << endl;

    cout << "Player 1: " << playerNames[player1] << endl;
    cout << "Player 2: " << playerNames[player2] << endl;

    cout << fixed << setprecision(2);

    // Column headings
    cout << endl;
    cout << left << setw(26) << "STATISTIC"
         << right << setw(15) << "Player 1"
         << setw(15) << "Player 2" << endl;

    cout << string(56, '-') << endl;

    // Games played
    cout << left << setw(26) << "Games played"
         << right << setw(15) << gamesPlayed[0]
         << setw(15) << gamesPlayed[1] << endl;

    // General statistics
    displayComparisonStat("Minutes per game",
                          totalMinutes[0], totalMinutes[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("Points per game",
                          totalPoints[0], totalPoints[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("Rebounds per game",
                          totalRebounds[0], totalRebounds[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("Assists per game",
                          totalAssists[0], totalAssists[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("Steals per game",
                          totalSteals[0], totalSteals[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("Blocks per game",
                          totalBlocks[0], totalBlocks[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("Fouls per game",
                          totalFouls[0], totalFouls[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("Turnovers per game",
                          totalTurnovers[0], totalTurnovers[1],
                          gamesPlayed[0], gamesPlayed[1]);

    // Shooting statistics
    cout << "\n--- SHOOTING STATISTICS ---" << endl;

    displayComparisonStat("FGM per game",
                          totalFGM[0], totalFGM[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("FGA per game",
                          totalFGA[0], totalFGA[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("3PM per game",
                          total3PM[0], total3PM[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("3PA per game",
                          total3PA[0], total3PA[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("FTM per game",
                          totalFTM[0], totalFTM[1],
                          gamesPlayed[0], gamesPlayed[1]);

    displayComparisonStat("FTA per game",
                          totalFTA[0], totalFTA[1],
                          gamesPlayed[0], gamesPlayed[1]);

    // Shooting efficiency
    cout << "\n--- SHOOTING EFFICIENCY ---" << endl;

    displayComparisonRatio("FG%",
                           totalFGM[0], totalFGA[0],
                           totalFGM[1], totalFGA[1], true);

    displayComparisonRatio("3P%",
                           total3PM[0], total3PA[0],
                           total3PM[1], total3PA[1], true);

    displayComparisonRatio("FT%",
                           totalFTM[0], totalFTA[0],
                           totalFTM[1], totalFTA[1], true);

    displayComparisonRatio("2P%",
                           calculateTwoPointCount(totalFGM[0], total3PM[0]),
                           calculateTwoPointCount(totalFGA[0], total3PA[0]),
                           calculateTwoPointCount(totalFGM[1], total3PM[1]),
                           calculateTwoPointCount(totalFGA[1], total3PA[1]), true);

    displayComparisonRatio("eFG%",
                           calculateEffectiveFieldGoals(totalFGM[0], total3PM[0]),
                           totalFGA[0],
                           calculateEffectiveFieldGoals(totalFGM[1], total3PM[1]),
                           totalFGA[1], true);

    displayComparisonRatio("TS% (estimated)",
                           totalPoints[0],
                           calculateTrueShootingDenominator(totalFGA[0], totalFTA[0]),
                           totalPoints[1],
                           calculateTrueShootingDenominator(totalFGA[1], totalFTA[1]),
                           true);

    displayComparisonRatio("Assist/turnover ratio",
                           totalAssists[0], totalTurnovers[0],
                           totalAssists[1], totalTurnovers[1], false);

    cout << string(56, '-') << endl;
}

void viewTeamStats(
    int playerCount,
    bool gameRecorded[][MAX_GAMES],
    double minutesPlayed[][MAX_GAMES],
    int points[][MAX_GAMES],
    int rebounds[][MAX_GAMES],
    int assists[][MAX_GAMES],
    int steals[][MAX_GAMES],
    int blocks[][MAX_GAMES],
    int fouls[][MAX_GAMES],
    int turnovers[][MAX_GAMES],
    int fieldGoalsMade[][MAX_GAMES],
    int fieldGoalsAttempted[][MAX_GAMES],
    int threePointersMade[][MAX_GAMES],
    int threePointersAttempted[][MAX_GAMES],
    int freeThrowsMade[][MAX_GAMES],
    int freeThrowsAttempted[][MAX_GAMES])
{
    // Check if any players are registered
    if (playerCount == 0)
    {
        cout << "\nNo players registered yet." << endl;
        return;
    }

    // Initialize team participation variables
    int activePlayers = 0;
    int teamGamesPlayed = 0;
    int playerGameEntries = 0;
    bool teamGameRecorded[MAX_GAMES] = {};
    // Initialize cumulative team statistics
    double totalMinutes = 0;
    int totalPoints = 0;
    int totalRebounds = 0;
    int totalAssists = 0;
    int totalSteals = 0;
    int totalBlocks = 0;
    int totalFouls = 0;
    int totalTurnovers = 0;
    int totalFGM = 0;
    int totalFGA = 0;
    int total3PM = 0;
    int total3PA = 0;
    int totalFTM = 0;
    int totalFTA = 0;

    // Loop through all registered players
    for (int player = 0; player < playerCount; player++)
    {
        bool playerActive = false;

        // Loop through all possible games
        for (int game = 0; game < MAX_GAMES; game++)
        {
            if (gameRecorded[player][game])
            {
                playerActive = true;
                playerGameEntries++;
                teamGameRecorded[game] = true;

                // Accumulate general statistics
                totalMinutes += minutesPlayed[player][game];
                totalPoints += points[player][game];
                totalRebounds += rebounds[player][game];
                totalAssists += assists[player][game];
                totalSteals += steals[player][game];
                totalBlocks += blocks[player][game];
                totalFouls += fouls[player][game];
                totalTurnovers += turnovers[player][game];

                // Accumulate shooting statistics
                totalFGM += fieldGoalsMade[player][game];
                totalFGA += fieldGoalsAttempted[player][game];
                total3PM += threePointersMade[player][game];
                total3PA += threePointersAttempted[player][game];
                totalFTM += freeThrowsMade[player][game];
                totalFTA += freeThrowsAttempted[player][game];
            }
        }

        if (playerActive)
        {
            activePlayers++;
        }
    }

    // Count unique team games
    for (int game = 0; game < MAX_GAMES; game++)
    {
        if (teamGameRecorded[game])
        {
            teamGamesPlayed++;
        }
    }

    // Check if any games have been recorded
    if (teamGamesPlayed == 0)
    {
        cout << "\nNo team game statistics recorded yet."
             << endl;
        return;
    }

    // Display team information
    cout << "\n========== TEAM STATISTICS =========="
         << endl;

    cout << "\nRegistered players: "
         << playerCount << endl;

    cout << "Active players: "
         << activePlayers << endl;

    cout << "Team games played: "
         << teamGamesPlayed << endl;

    cout << "Individual game entries: "
         << playerGameEntries << endl;
    cout << fixed << setprecision(2);

    // Display column headings
    cout << endl;

    cout << left << setw(26) << "STATISTIC"
         << right << setw(12) << "TOTAL"
         << setw(14) << "PER GAME" << endl;

    cout << string(52, '-') << endl;

    // General statistics
    displayStat("Minutes played", totalMinutes, teamGamesPlayed);
    displayStat("Points", totalPoints, teamGamesPlayed);
    displayStat("Rebounds", totalRebounds, teamGamesPlayed);
    displayStat("Assists", totalAssists, teamGamesPlayed);
    displayStat("Steals", totalSteals, teamGamesPlayed);
    displayStat("Blocks", totalBlocks, teamGamesPlayed);
    displayStat("Personal fouls", totalFouls, teamGamesPlayed);
    displayStat("Turnovers", totalTurnovers, teamGamesPlayed);

    // Shooting statistics
    cout << "\n--- SHOOTING STATISTICS ---" << endl;

    displayStat("Field goals made", totalFGM, teamGamesPlayed);
    displayStat("Field goals attempted", totalFGA, teamGamesPlayed);
    displayStat("Three-pointers made", total3PM, teamGamesPlayed);
    displayStat("Three-pointers attempted", total3PA, teamGamesPlayed);
    displayStat("Free throws made", totalFTM, teamGamesPlayed);
    displayStat("Free throws attempted", totalFTA, teamGamesPlayed);
    // Shooting efficiency
    cout << "\n--- SHOOTING EFFICIENCY ---" << endl;

    displayPercentage("FG%", totalFGM, totalFGA);

    displayPercentage("3P%", total3PM, total3PA);

    displayPercentage("FT%", totalFTM, totalFTA);

    displayPercentage("2P%",
                      calculateTwoPointCount(totalFGM, total3PM),
                      calculateTwoPointCount(totalFGA, total3PA));

    displayPercentage("eFG%",
                      calculateEffectiveFieldGoals(totalFGM, total3PM),
                      totalFGA);

    displayPercentage("TS% (estimated)",
                      totalPoints,
                      calculateTrueShootingDenominator(totalFGA, totalFTA));

    // Assist-to-turnover ratio
    cout << left << setw(26) << "Assist/turnover ratio";

    if (totalTurnovers > 0)
    {
        cout << right << setw(12)
             << calculateRatio(totalAssists, totalTurnovers, false) << endl;
    }
    else
    {
        cout << right << setw(12) << "N/A" << endl;
    }

    cout << string(52, '-') << endl;
}

int main()
{

    // Player information
    int playerCount = 0;
    string playerNames[MAX_PLAYERS];

    // Game participation
    bool gameRecorded[MAX_PLAYERS][MAX_GAMES] = {};

    // General game statistics
    double minutesPlayed[MAX_PLAYERS][MAX_GAMES] = {};
    int points[MAX_PLAYERS][MAX_GAMES] = {};
    int rebounds[MAX_PLAYERS][MAX_GAMES] = {};
    int assists[MAX_PLAYERS][MAX_GAMES] = {};
    int steals[MAX_PLAYERS][MAX_GAMES] = {};
    int blocks[MAX_PLAYERS][MAX_GAMES] = {};
    int fouls[MAX_PLAYERS][MAX_GAMES] = {};
    int turnovers[MAX_PLAYERS][MAX_GAMES] = {};

    // Shooting statistics
    int fieldGoalsMade[MAX_PLAYERS][MAX_GAMES] = {};
    int fieldGoalsAttempted[MAX_PLAYERS][MAX_GAMES] = {};

    int threePointersMade[MAX_PLAYERS][MAX_GAMES] = {};
    int threePointersAttempted[MAX_PLAYERS][MAX_GAMES] = {};

    int freeThrowsMade[MAX_PLAYERS][MAX_GAMES] = {};
    int freeThrowsAttempted[MAX_PLAYERS][MAX_GAMES] = {};

    // Menu selection
    int choice = 0;

    // While loop for main menu
    while (choice != 9)
    {
        displayMenu();

        choice = readInt("\nEnter your choice: ", 1, 9);

        // Switch statement for menu options
        switch (choice)
        {
        case 1:
            if (playerCount < MAX_PLAYERS)
            {
                registerPlayer(playerNames, playerCount);
                playerCount++;
            }
            else
            {
                cout << "Team roster is full." << endl;
            }
            break;

        case 2:
            displayRoster(playerNames, playerCount);
            break;

        case 3:
            recordGameStats(
                playerNames, playerCount,
                gameRecorded, minutesPlayed,
                points, rebounds, assists,
                steals, blocks, fouls, turnovers,
                fieldGoalsMade, fieldGoalsAttempted,
                threePointersMade, threePointersAttempted,
                freeThrowsMade, freeThrowsAttempted);
            break;

        case 4:
            displayGameHistory(
                playerNames, playerCount,
                gameRecorded, minutesPlayed,
                points, rebounds, assists,
                steals, blocks, fouls, turnovers,
                fieldGoalsMade, fieldGoalsAttempted,
                threePointersMade, threePointersAttempted,
                freeThrowsMade, freeThrowsAttempted);
            break;

        case 5:
        case 6:
            analyzePlayerStats(
                playerNames, playerCount,
                gameRecorded, minutesPlayed,
                points, rebounds, assists,
                steals, blocks, fouls, turnovers,
                fieldGoalsMade, fieldGoalsAttempted,
                threePointersMade, threePointersAttempted,
                freeThrowsMade, freeThrowsAttempted,
                choice == 6);
            break;

        case 7:
            comparePlayers(
                playerNames, playerCount,
                gameRecorded, minutesPlayed,
                points, rebounds, assists,
                steals, blocks, fouls, turnovers,
                fieldGoalsMade, fieldGoalsAttempted,
                threePointersMade, threePointersAttempted,
                freeThrowsMade, freeThrowsAttempted);
            break;

        case 8:
            viewTeamStats(
                playerCount,
                gameRecorded, minutesPlayed,
                points, rebounds, assists,
                steals, blocks, fouls, turnovers,
                fieldGoalsMade, fieldGoalsAttempted,
                threePointersMade, threePointersAttempted,
                freeThrowsMade, freeThrowsAttempted);
            break;

        case 9:
            cout << "Program Ended." << endl;
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}
