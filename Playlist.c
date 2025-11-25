#include "singly_linked_list.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRACK_TITLE_SIZE 60

#define PLAYLIST_IN_PATH "playlist.txt"
#define PLAYLIST_OUT_PATH "playlist-out.txt"

typedef char Data[TRACK_TITLE_SIZE];

Node *playlist = NULL;

/// Fjerner '\n' til sidst i en linje, hvis den findes.
char *remove_newline_if_exists(char *line) {
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
    }
    return line;
}

/// Læser linjer fra filen `filename` og laver en node for hver linje.
Node **load_file(const char *filename, Node **list) {
    // Åbn filen til læsning
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror(filename);
        exit(EXIT_FAILURE);
    }

    char line[TRACK_TITLE_SIZE];

    // Læs én linje ad gangen
    while (fgets(line, sizeof(line), f)) {
        remove_newline_if_exists(line);

        // Ny node
        Node *new_node = (Node *)malloc(sizeof(Node));
        if (!new_node) {
            perror("malloc node");
            exit(EXIT_FAILURE);
        }
        new_node->next = NULL;

        // Allokér plads til selve tekststrengen (Data = char[TRACK_TITLE_SIZE])
        Data *data = (Data *)malloc(sizeof(Data));
        if (!data) {
            perror("malloc data");
            exit(EXIT_FAILURE);
        }

        // Kopiér linjen ind i data
        strncpy(*data, line, TRACK_TITLE_SIZE);
        (*data)[TRACK_TITLE_SIZE - 1] = '\0'; // sikker null-terminering

        new_node->data = data;

        // Sæt noden ind bagerst i listen
        if (*list == NULL) {
            *list = new_node;
        } else {
            Node *current = *list;
            while (current->next) {
                current = current->next;
            }
            current->next = new_node;
        }
    }

    fclose(f);
    return list;
}

/// Gemmer listen i filen `filename`.
void save_file(const char *filename, Node *list) {
    // Åbn filen til skrivning (overskriver hvis den findes)
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror(filename);
        exit(EXIT_FAILURE);
    }

    Node *current = list;
    while (current) {
        // cast til Data* og dereference → selve strengen
        fprintf(f, "%s\n", *(Data *)current->data);
        current = current->next;
    }

    fclose(f);
}

void print_tracks(const Node *const playlist) {
    const Node *current = playlist;
    for (size_t i = 1; current; i++, current = current->next) {
        printf("%2zu: %s\n", i, (char *)current->data);
    }
}

int main(void) {
    // Indlæs playlisten fra fil
    load_file(PLAYLIST_IN_PATH, &playlist);
    puts("Loaded tracks:");
    print_tracks(playlist);

    // Slet node nr. 4
    size_t node_index_to_del = 4;
    free(delete_at(&playlist, node_index_to_del));

    // Indsæt en ny node på position 3
    Node node = { .data = "Tarkan – Şımarık 💋", .next = NULL };
    insert_at(&playlist, 3, &node);

    // Gem den nye liste til fil
    save_file(PLAYLIST_OUT_PATH, playlist);

    return 0;
}
