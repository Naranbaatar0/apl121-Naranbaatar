#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 100
#define NAME_LEN 30
#define DATA_FILE "data/players.txt"

typedef struct {
    char name[NAME_LEN];
    char team[NAME_LEN];
    int games;
    int onePoint;
    int twoPoint;
    int threePoint;
    int totalPoints;
} Player;

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

int readInt(const char *prompt, int min, int max) {
    int value, ok;
    char extra;
    do {
        printf("%s", prompt);
        ok = scanf("%d", &value);
        if (ok != 1) {
            printf("Buruu orolt. Buhlel too oruulna uu.\n");
            clearInput();
            value = min - 1;
        } else {
            extra = (char)getchar();
            while (extra != '\n' && extra != EOF) extra = (char)getchar();
            if (value < min || value > max)
                printf("%d-%d hoorond utga oruulna uu.\n", min, max);
        }
    } while (value < min || value > max);
    return value;
}

void readWord(const char *prompt, char *out, int size) {
    do {
        printf("%s", prompt);
        if (scanf("%29s", out) != 1) {
            clearInput();
            out[0] = '\0';
        }
        clearInput();
        if (strlen(out) == 0)
            printf("Hooson bish ner oruulna uu.\n");
    } while (strlen(out) == 0 || strlen(out) >= (size_t)size);
}

int calculatePoints(int one, int two, int three) {
    return one + 2 * two + 3 * three;
}

int loadPlayers(Player players[], int capacity) {
    FILE *fp = fopen(DATA_FILE, "r");
    int count = 0;
    if (fp == NULL) return 0;

    while (count < capacity &&
           fscanf(fp, "%29s %29s %d %d %d %d %d",
                  players[count].name, players[count].team,
                  &players[count].games, &players[count].onePoint,
                  &players[count].twoPoint, &players[count].threePoint,
                  &players[count].totalPoints) == 7) {
        count++;
    }
    fclose(fp);
    return count;
}

void savePlayers(const Player players[], int count) {
    FILE *fp = fopen(DATA_FILE, "w");
    int i;
    if (fp == NULL) {
        printf("Aldaa: data/players.txt file neegdsenгүй.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        fprintf(fp, "%s %s %d %d %d %d %d\n",
                players[i].name, players[i].team, players[i].games,
                players[i].onePoint, players[i].twoPoint,
                players[i].threePoint, players[i].totalPoints);
    }
    fclose(fp);
}

void addPlayer(Player *players, int *count) {
    Player *p;
    if (*count >= MAX_PLAYERS) {
        printf("Burtgeliin deed hemjeend hursen.\n");
        return;
    }
    p = &players[*count];
    readWord("Toglogchiin ner (zai avahgui): ", p->name, NAME_LEN);
    readWord("Bag/club: ", p->team, NAME_LEN);
    p->games = readInt("Togloson togloltiin too (1-100): ", 1, 100);
    p->onePoint = readInt("1 onoonii amjilttai shidelt (0-500): ", 0, 500);
    p->twoPoint = readInt("2 onoonii amjilttai shidelt (0-500): ", 0, 500);
    p->threePoint = readInt("3 onoonii amjilttai shidelt (0-500): ", 0, 500);
    p->totalPoints = calculatePoints(p->onePoint, p->twoPoint, p->threePoint);
    (*count)++;
    printf("%s amjilttai burtgegdlee.\n", p->name);
}

void listPlayers(const Player players[], int count) {
    int i;
    if (count == 0) {
        printf("Odoogoor toglogch burtgeegui baina.\n");
        return;
    }
    printf("\n%-4s %-18s %-18s %7s %7s %7s %7s %8s\n",
           "No", "Name", "Team", "Games", "1PT", "2PT", "3PT", "Points");
    printf("--------------------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-4d %-18s %-18s %7d %7d %7d %7d %8d\n",
               i + 1, players[i].name, players[i].team, players[i].games,
               players[i].onePoint, players[i].twoPoint,
               players[i].threePoint, players[i].totalPoints);
    }
}

int searchPlayer(const Player players[], int count, const char *name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(players[i].name, name) == 0)
            return i;
    }
    return -1;
}

void sortPlayers(Player *players, int count) {
    int i, j;
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (players[j].totalPoints < players[j + 1].totalPoints) {
                Player temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
            }
        }
    }
}

int recursiveTotal(const Player players[], int count) {
    if (count <= 0) return 0;
    return players[count - 1].totalPoints + recursiveTotal(players, count - 1);
}

void updateStats(Player *players, int count) {
    char name[NAME_LEN];
    int index;
    if (count == 0) {
        printf("Shinechleh toglogch alga.\n");
        return;
    }
    readWord("Shinechleh toglogchiin ner: ", name, NAME_LEN);
    index = searchPlayer(players, count, name);
    if (index == -1) {
        printf("Toglogch oldsongui.\n");
        return;
    }
    printf("%s-iin statistikiig shinechilne.\n", players[index].name);
    players[index].games = readInt("Togloson togloltiin too (1-100): ", 1, 100);
    players[index].onePoint = readInt("1 onoonii amjilttai shidelt (0-500): ", 0, 500);
    players[index].twoPoint = readInt("2 onoonii amjilttai shidelt (0-500): ", 0, 500);
    players[index].threePoint = readInt("3 onoonii amjilttai shidelt (0-500): ", 0, 500);
    players[index].totalPoints = calculatePoints(
        players[index].onePoint, players[index].twoPoint, players[index].threePoint
    );
    printf("Medeelel shinechlegdlee.\n");
}

void showTopThree(Player players[], int count) {
    int i, limit = count < 3 ? count : 3;
    sortPlayers(players, count);
    printf("\nTOP %d:\n", limit);
    for (i = 0; i < limit; i++)
        printf("%d. %s — %d onoо\n", i + 1, players[i].name, players[i].totalPoints);
}

void showMenu(void) {
    printf("\n========== MAIN MENU ==========\n");
    printf("1. Toglogch nemeh\n2. Buh toglogch harah\n3. Nereer haih\n");
    printf("4. Onoogoor erembleh / Top 3\n5. Statistikiig shinechleh\n");
    printf("6. Niit bagiin onoo (rekurs)\n0. Hadgalaad garah\n");
}

void handleSearch(const Player players[], int count) {
    char name[NAME_LEN];
    int index;
    readWord("Haikh toglogchiin ner: ", name, NAME_LEN);
    index = searchPlayer(players, count, name);
    if (index >= 0)
        printf("Oldloo: %s, bag %s, %d onoo\n", players[index].name,
               players[index].team, players[index].totalPoints);
    else
        printf("Toglogch oldsongui.\n");
}

void handleChoice(Player players[], int *count, int choice) {
    switch (choice) {
        case 1: addPlayer(players, count); savePlayers(players, *count); break;
        case 2: listPlayers(players, *count); break;
        case 3: handleSearch(players, *count); break;
        case 4: showTopThree(players, *count); savePlayers(players, *count); break;
        case 5: updateStats(players, *count); savePlayers(players, *count); break;
        case 6: printf("Buh toglogchiin niit onoo: %d\n", recursiveTotal(players, *count)); break;
        case 0: savePlayers(players, *count); printf("Medeelel hadgalagdlaa. Bayartai!\n"); break;
    }
}

int main(void) {
    Player players[MAX_PLAYERS];
    int count = loadPlayers(players, MAX_PLAYERS);
    int choice;
    printf("Basketball Stats Manager — %d toglogch achaallaa.\n", count);
    do {
        showMenu();
        choice = readInt("Songoltoo oruul (0-6): ", 0, 6);
        handleChoice(players, &count, choice);
    } while (choice != 0);
    return 0;
}
