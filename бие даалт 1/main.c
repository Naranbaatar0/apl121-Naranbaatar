#include <stdio.h>
#include <string.h>

#define MAX_PLAYERS 12
#define MIN_PLAYERS 5
#define MAX_NAME 30

typedef struct {
    char name[MAX_NAME];
    int onePoint;
    int twoPoint;
    int threePoint;
    int totalPoints;
} Player;

int readIntRange(const char *prompt, int min, int max) {
    int value, ok;
    char extra;
    do {
        printf("%s", prompt);
        ok = scanf("%d", &value);
        if (ok != 1) {
            printf("Buruu orolt! Buhlel too oruulna uu.\n");
            while ((extra = getchar()) != '\n' && extra != EOF) {}
            value = min - 1;
        } else {
            while ((extra = getchar()) != '\n' && extra != EOF) {}
            if (value < min || value > max)
                printf("%d-%d hoorond utga oruulna uu.\n", min, max);
        }
    } while (value < min || value > max);
    return value;
}

int calculatePoints(int one, int two, int three) {
    return one + 2 * two + 3 * three;
}

const char *getCategory(int points) {
    if (points >= 25) return "Star";
    else if (points >= 15) return "Good";
    else if (points >= 8) return "Average";
    else return "Developing";
}

void swapPlayers(Player *a, Player *b) {
    Player temp = *a;
    *a = *b;
    *b = temp;
}

int main(void) {
    Player players[MAX_PLAYERS];
    int n, i, j, mvpIndex = 0;

    printf("=== BASKETBALL STATS ===\n");
    n = readIntRange("Toglogchdiin too (5-12): ", MIN_PLAYERS, MAX_PLAYERS);

    for (i = 0; i < n; i++) {
        printf("\n%d-r toglogch\n", i + 1);
        printf("Ner (zai avahgui): ");
        scanf("%29s", players[i].name);

        players[i].onePoint = readIntRange("1 onoonii amjilttai shidelt (0-50): ", 0, 50);
        players[i].twoPoint = readIntRange("2 onoonii amjilttai shidelt (0-50): ", 0, 50);
        players[i].threePoint = readIntRange("3 onoonii amjilttai shidelt (0-50): ", 0, 50);

        players[i].totalPoints = calculatePoints(
            players[i].onePoint, players[i].twoPoint, players[i].threePoint
        );
    }

    printf("\n%-4s %-18s %8s %8s %8s %8s %-12s\n",
           "No", "Name", "1PT", "2PT", "3PT", "TOTAL", "Category");
    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%-4d %-18s %8d %8d %8d %8d %-12s\n",
               i + 1, players[i].name, players[i].onePoint,
               players[i].twoPoint, players[i].threePoint,
               players[i].totalPoints, getCategory(players[i].totalPoints));
        if (players[i].totalPoints > players[mvpIndex].totalPoints)
            mvpIndex = i;
    }

    /* Bubble sort: highest total points first. */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (players[j].totalPoints < players[j + 1].totalPoints)
                swapPlayers(&players[j], &players[j + 1]);
        }
    }

    printf("\nMVP: %s (%d points)\n", players[0].name, players[0].totalPoints);
    printf("TOP 3 PLAYERS:\n");
    for (i = 0; i < 3 && i < n; i++) {
        printf("%d. %-18s %d points\n", i + 1, players[i].name, players[i].totalPoints);
    }

    if (n >= MIN_PLAYERS && players[0].totalPoints >= 25)
        printf("Bagiin amjilt: MVP 25-aas deesh onoo avsan.\n");

    return 0;
}
