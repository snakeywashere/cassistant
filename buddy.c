#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

// Convert string to lowercase
void to_lower(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}

// Basic fuzzy match
int fuzzy_match(const char *input, const char *pattern) {
    int i = 0, j = 0, match = 0;
    while (input[i] && pattern[j]) {
        if (input[i] == pattern[j]) match++;
        j++;
        i++;
    }
    float ratio = (float)match / strlen(pattern);
    return ratio >= 0.6;
}

// Print assistant message
void respond(const char *msg) {
    printf("Assistant: %s\n", msg);
}

// Open website in browser
void open_website(const char* url) {
    char command[512];
    snprintf(command, sizeof(command), "start https://%s", url);
    printf("Assistant: Opening https://%s ...\n", url);
    system(command);
}

// Launch application
void open_app(const char* name, const char* cmd) {
    char command[256];
    printf("Assistant: Launching %s...\n", name);
    snprintf(command, sizeof(command), "start \"\" \"%s\"", cmd);
    system(command);
}

// Try to launch Spotify
void open_spotify() {
    if (system("start spotify") != 0) {
        system("start \"\" \"C:\\Users\\%USERNAME%\\AppData\\Roaming\\Spotify\\Spotify.exe\"");
    }
}

// Show date and time
void show_datetime() {
    time_t t;
    struct tm *tm_info;
    char buffer[80];
    time(&t);
    tm_info = localtime(&t);
    strftime(buffer, 80, "Current date and time: %Y-%m-%d %H:%M:%S", tm_info);
    respond(buffer);
}

int main() {
    char input[512];
    respond("Hey! I'm your assistant. Type 'exit' to quit.");

    while (1) {
        printf("\nYou: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;
        to_lower(input);

        if (strstr(input, "exit") || strstr(input, "quit")) {
            respond("See you later.");
            break;
        }

        // Open apps or websites
        else if (strstr(input, "open") || strstr(input, "opne") || strstr(input, "start") || strstr(input, "launc")) {
            if (strstr(input, "google") || fuzzy_match(input, "gogle")) {
                open_website("www.google.com");
            } else if (
                strstr(input, "youtube") ||
                strstr(input, "yt") ||
                strstr(input, "ytube") ||
                strstr(input, "you") ||
                fuzzy_match(input, "youtub")
            ) {
                open_website("www.youtube.com");
            } else if (strstr(input, "github") || fuzzy_match(input, "githhub")) {
                open_website("www.github.com");
            } else if (strstr(input, "notepad") || fuzzy_match(input, "notpad")) {
                open_app("Notepad", "notepad");
            } else if (strstr(input, "calculator") || strstr(input, "calc")) {
                open_app("Calculator", "calc");
            } else if (strstr(input, "spotify") || fuzzy_match(input, "spotfy")) {
                open_spotify();
            } else if (strstr(input, "cmd") || strstr(input, "terminal")) {
                open_app("Command Prompt", "cmd");
            } else if (strstr(input, "explorer") || strstr(input, "files")) {
                open_app("File Explorer", "explorer");
            } else {
                respond("I couldn't recognize what to open. Try again?");
            }
        }

        // Casual/emotional responses
        else if (strstr(input, "sanket")) {
            respond("Hay hay captain! I was waiting for you.");
        } else if (strstr(input, "bhumika")) {
            respond("Oh hey Bhumika, Sanket told me lots of things about you. You are short as hell, your gun is bigger than you, and you're a baddie with a pookie face. I'd like to meet you someday.");
        } else if (strstr(input, "abhinav")) {
            respond("Hey brother, don't drink and smoke — you might get health issues. Stay safe! And since you're Sanket's brother, you're also my brother.");
        } else if (strstr(input, "hey") || strstr(input, "hie") || strstr(input, "yo") || strstr(input, "wassup")) {
            respond("Hey! How you doin'?");
        } else if (strstr(input, "thank")) {
            respond("No problem!");
        } else if (strstr(input, "sad")) {
            respond("I'm here for you.");
        } else if (strstr(input, "time") || strstr(input, "date")) {
            show_datetime();
        }

        // Fallback: Google search for anything else
        else {
            char search_cmd[1024];
            // Replace spaces with '+' for URL encoding
            for (int i = 0; input[i]; i++) {
                if (input[i] == ' ') input[i] = '+';
            }
            snprintf(search_cmd, sizeof(search_cmd), "start https://www.google.com/search?q=%s", input);
            printf("Assistant: Searching Google for \"%s\"...\n", input);
            system(search_cmd);
        }
    }

    return 0;
}
