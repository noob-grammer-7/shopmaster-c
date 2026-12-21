#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

#ifdef _WIN32
#include <windows.h>
#include <direct.h> // _mkdir
#include <conio.h>  // _getch
#include <io.h>     // _isatty
#define isatty _isatty
#define fileno _fileno
#else
#include <sys/stat.h> // mkdir
#include <termios.h>  // turn off echo
#include <unistd.h>   // isatty
#endif

#include "common.h"

const char app_name[] = "Shop Master - Shop Management";
char buffer[BUFFER_SIZE];

// clear screen
void common_clear_screen()
{
    fflush(stdout); // print what is pending before the screen is cleared
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// new line
void common_new_line(int count)
{
    for (int i = 0; i < count; i++)
    {
        printf("\n");
    }
}

// header
void common_header()
{
    common_clear_screen();
    printf("------------------------------------------\n");
    printf("%7s %s\n", " ", app_name);
    printf("------------------------------------------\n\n");
}

// show option
void common_show_option(int num, const char *title)
{
    printf("%-38s [%d]\n\n", title, num);
}

// capitalize first character
void capitalize_first_character(char *str)
{
    if (str[0] != '\0')
    {
        str[0] = toupper((unsigned char)str[0]);
    }
}

// get word case
void get_word_case(char *str)
{
    size_t i, length = strlen(str);

    for (i = 0; i < length; i++)
    {
        // first character, or a character right after a space (never reads str[-1])
        if ((i == 0 || isspace((unsigned char)str[i - 1])) && isalpha((unsigned char)str[i]))
        {
            str[i] = toupper((unsigned char)str[i]);
        }
    }
}

// read a line from stdin into str (newline removed, rest of a long line discarded)
void read_line(char *str, int size)
{
    int ch;

    if (!fgets(str, size, stdin))
    {
        // input closed: no answer will ever come, so asking again would loop forever
        printf("\n");
        exit(0);
    }

    if (strchr(str, '\n'))
    {
        str[strcspn(str, "\n")] = '\0';
    }
    else
    {
        while ((ch = getchar()) != '\n' && ch != EOF) // discard the overflow
            ;
    }
}

// true if only spaces are left
static bool only_spaces(const char *str)
{
    while (isspace((unsigned char)*str))
    {
        str++;
    }

    return *str == '\0';
}

// read an integer; returns false if the input isn't a whole number that fits in an int
bool read_int(int *value)
{
    char line[50], *end;
    long number;

    read_line(line, sizeof(line));

    errno = 0;
    number = strtol(line, &end, 10);

    if (end == line || !only_spaces(end) || errno == ERANGE || number < INT_MIN || number > INT_MAX)
    {
        return false;
    }

    *value = (int)number;

    return true;
}

// read a decimal number; returns false if the input isn't a normal number ("nan" and "inf" aren't)
bool read_decimal(double *value)
{
    char line[50], *end;
    double number;

    read_line(line, sizeof(line));

    number = strtod(line, &end);

    if (end == line || !only_spaces(end) || !isfinite(number))
    {
        return false;
    }

    *value = number;

    return true;
}

// read a menu choice; returns '\0' unless exactly one character was entered (so "12" isn't "1")
char read_menu_choice()
{
    char line[50], choice, extra;

    read_line(line, sizeof(line));

    return sscanf(line, " %c %c", &choice, &extra) == 1 ? choice : '\0';
}

// wait for the enter key; anything typed before it is discarded
void wait_for_enter()
{
    char line[50];

    read_line(line, sizeof(line));
}

// round an amount to 2 decimals, so calculations match the amounts shown
double round_money(double amount)
{
    return round(amount * 100) / 100;
}

// read one key without echoing it to the screen
static int read_hidden_key()
{
#ifdef _WIN32
    return _getch();
#else
    int ch;
    struct termios old_settings, new_settings;

    tcgetattr(STDIN_FILENO, &old_settings);
    new_settings = old_settings;
    new_settings.c_lflag &= ~(ICANON | ECHO); // no line buffering, no echo
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);

    return ch;
#endif
}

// read a password, showing * for each character; spaces aren't allowed in passwords
void read_password(char *password, int size)
{
    int ch, length = 0;
    char *space;

    // input isn't typed at a keyboard (e.g. piped in): read a plain line
    if (!isatty(fileno(stdin)))
    {
        read_line(password, size);
        space = strchr(password, ' ');
        if (space)
        {
            *space = '\0';
        }
        return;
    }

    while (1)
    {
        ch = read_hidden_key();

        if (ch == '\r' || ch == '\n' || ch == EOF) // enter
        {
            break;
        }

        if (ch == '\b' || ch == 127) // backspace :: remove the last * from the screen too
        {
            if (length > 0)
            {
                length--;
                printf("\b \b");
            }
        }
#ifdef _WIN32
        else if (ch == 0 || ch == 0xE0) // arrow / function keys send two codes: ignore both
        {
            _getch();
        }
#endif
        else if (ch == 3) // ctrl + c
        {
            printf("\n");
            exit(0);
        }
        else if (isprint(ch) && ch != ' ' && length < size - 1)
        {
            password[length++] = (char)ch;
            printf("*");
        }

        fflush(stdout);
    }

    password[length] = '\0';
    printf("\n");
}

// ask a yes/no question; anything other than y/Y counts as no
bool confirm(const char *question)
{
    char line[50], choice = 'n';

    printf("%s [y/n]? ", question);
    read_line(line, sizeof(line));
    sscanf(line, " %c", &choice);

    return choice == 'y' || choice == 'Y';
}

// show message
void show_message(enum MessageType type, char *str, bool show_instruction, int preceding, int succeeding)
{
    // set color
#ifdef _WIN32
    // windows console colors (0-15)
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, type);
#else
    // ANSI colours for Linux/macOS (matched to the Windows attribute values above)
    switch (type)
    {
    case info: // blue
        printf("\033[34m");
        break;
    case success: // green
        printf("\033[32m");
        break;
    case failure: // red
        printf("\033[31m");
        break;
    case warning: // yellow
        printf("\033[33m");
        break;
    default: // reset
        printf("\033[0m");
        break;
    }
#endif

    common_new_line(preceding); // preceeding new line

    printf("%s", str); // show string

    common_new_line(succeeding); // succeeding new line

// reset color
#ifdef _WIN32
    // windows console colors (0-15)
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, standard);
#else
    printf("\033[0m");
#endif

    if (show_instruction)
    {
        printf("Press enter key to continue...");
    }
}

// create the data folder if it doesn't exist yet
bool ensure_data_dir()
{
#ifdef _WIN32
    _mkdir(DATA_DIR);
#else
    mkdir(DATA_DIR, 0755);
#endif

    // check that a file can be created there
    FILE *fp = fopen(DATA_DIR ".write_test", "wb");

    if (!fp)
    {
        return false;
    }

    fclose(fp);
    remove(DATA_DIR ".write_test");

    return true;
}

// replace path with a fully written temp file; the temp file is removed on failure
bool replace_file(const char *temp, const char *path)
{
    if (remove(path) != 0)
    {
        FILE *fp = fopen(path, "rb"); // a missing file is fine, any other failure is not

        if (fp)
        {
            fclose(fp);
            remove(temp);
            return false;
        }
    }

    if (rename(temp, path) != 0)
    {
        remove(temp);
        return false;
    }

    return true;
}

// password encryption :: a position-dependent XOR stream over the whole fixed-size field,
// so the stored bytes (including the padding after the password) are scrambled in the
// binary file. XOR is its own inverse, so the same routine both encrypts and decrypts.
static const char password_key[] = "Sh0pM@st3r::BinaryVault";

static void apply_password_cipher(char *field, size_t size)
{
    size_t i;
    size_t key_length = sizeof(password_key) - 1;
    unsigned char state = 0x5A;

    for (i = 0; i < size; i++)
    {
        state = (unsigned char)(state * 33 + 17 + i); // varies per byte position
        field[i] = (char)((unsigned char)field[i] ^ (unsigned char)password_key[i % key_length] ^ state);
    }
}

// encrypt a password field in place (call just before writing it to a file)
void encrypt_password(char *field, size_t size)
{
    size_t length = strnlen(field, size);

    // clear leftover bytes after the password so nothing stale is written
    memset(field + length, 0, size - length);

    apply_password_cipher(field, size);
}

// decrypt a password field in place (call just after reading it from a file)
void decrypt_password(char *field, size_t size)
{
    apply_password_cipher(field, size);

    field[size - 1] = '\0'; // never trust a field read from disk to be terminated
}
