#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define LOG_FILE_NAME "LOG.txt"
#define PLAYLIST_FILE_NAME "PLAYLIST.txt"
#define ID_LEN 5     /* width of the id column             */
#define FIELD_LEN 30 /* width of artist / album / track    */
#define ALBUM_LEN 29
#define TRACK_NUMBER_LEN 9
#define NAME_LEN (FIELD_LEN + 1) /* array size, with '\0'   */
#define LINE_LEN 256

/* column where each field starts (each field + one space) */
#define ID_POS (0)
#define ARTIST_POS (ID_POS + ID_LEN + 1)
#define ALBUM_POS (ARTIST_POS + FIELD_LEN + 1)
#define TRACKNO_POS (ALBUM_POS + ALBUM_LEN - 1 /*mistake in file*/ + 1)
#define TRACK_POS (TRACKNO_POS + TRACK_NUMBER_LEN + 1)

#define BY_ARTIST_NAME 1
#define BY_ALBUM_NAME 2
#define BY_TRACK_NAME 3

typedef FILE *FILE_PTR;

FILE_PTR files[2]; // //Can be used only after open log

typedef struct Song
{
    int id, trackNo;
    char artist[NAME_LEN], album[NAME_LEN], track[NAME_LEN];

} Song;

typedef struct Song_Node
{
    Song song;
    struct Song_Node *next;
    struct Song_Node *prev;

} Song_Node;

//=========================================================
// List operations

/**
 * Empty song, fill later  by caller
 */
Song_Node *CreateNode()
{
    Song_Node *node = malloc(sizeof(Song_Node));
    if (node == NULL)
    {
        return NULL;
    }

    // for easier debugging
    node->song.id = 0;
    node->song.album[0] = 0;
    node->song.artist[0] = 0;
    node->song.track[0] = 0;
    node->song.trackNo = 0;

    node->next = NULL;
    node->prev = NULL;
    return node;
}

Song_Node *AddNode(Song_Node *list, Song_Node *node)
{
    if (node == NULL)
    {
        return list;
    }
    if (list == NULL)
    {
        return node;
    }

    Song_Node *last = list;
    while (last->next != NULL)
    {
        last = last->next;
    }
    last->next = node;
    node->prev = last;
    return list;
}

void FreeList(Song_Node *list)
{
    while (list != NULL)
    {
        Song_Node *next = list->next;
        free(list);
        list = next;
    }
}

int ListLenght(Song_Node *list)
{
    Song_Node *lenght;
    lenght = list;
    int i = 0;
    while (lenght != NULL)
    {
        lenght = lenght->next;
        i++;
    }

    return i;
}
// end of lis toperations
//=============================================

FILE *OpenLogFile(const char *logfilename)
{
    FILE *fout = fopen(logfilename, "a");

    return fout;
}

void trimRight(char *s)
{
    int i = (int)strlen(s) - 1;
    while (i >= 0 && (s[i] == ' ' || s[i] == '\n' || s[i] == '\r'))
        s[i--] = '\0';
}

/*
 * trimLeft - remove spaces and tabs from the START of s.
 * Works in place: s itself is changed.
 * Example: "   Avatar"  ->  "Avatar"
 */
void trimLeft(char *s)
{
    int i = 0; /* index of the first char that is NOT a space */

    /* move i forward over all the spaces/tabs at the start.
     * The loop stops at the first real char, or at '\0'
     * (if the string is all spaces or empty).
     */
    while (s[i] == ' ' || s[i] == '\t')
        i++;

    /* if there were spaces (i > 0), shift the rest of the string
     * i places to the left, over the spaces.
     *   s + i          - where the real text starts
     *   strlen(s+i)+1  - how many chars to move, including the '\0'
     * memmove (not strcpy) is used because source and destination
     * overlap - they are the same string.
     */
    if (i > 0)
        memmove(s, s + i, strlen(s + i) + 1);
}

/* one line -> new Song, or NULL if the line is not a valid record */
void copyField(char *dst, const char *src, int len)
{
    strncpy(dst, src, len);
    dst[len] = '\0'; // string end
    trimRight(dst);
    trimLeft(dst);
}

bool ParseSongLine(const char *line, Song *song)
{

    if (strlen(line) <= TRACKNO_POS)
        return false; /* empty or broken line */
    if (sscanf(line, "%d", &song->id) != 1)
        return false; /* header line: "ID" is not a number */

    copyField(song->artist, line + ARTIST_POS, FIELD_LEN);
    copyField(song->album, line + ALBUM_POS, FIELD_LEN);
    copyField(song->track, line + TRACK_POS, FIELD_LEN);

    song->trackNo = atoi(line + TRACKNO_POS);

    return true;
}

bool LoadSongs(const char *filename, Song_Node **song_list)
{

    // return NULL in casde of empty list with it is valid result
    FILE *fin = fopen(filename, "r");
    if (fin == NULL)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i], "File %s Not Found\n", filename);

        return false;
    }
    Song_Node *list = NULL;
    char line[512];
    while (true)
    {
        if (fgets(line, 512, fin) == NULL)
        {
            break;
        }
        Song_Node *song = CreateNode();

        bool success = ParseSongLine(line, &song->song);
        if (success)
        {
            list = AddNode(list, song);
        }
        else
        {
            FreeList(song);
        }
    }
    fclose(fin);
    *song_list = list;
    return true;
}

void WriteSongFile(const char *filename, Song_Node *song_list)
{
    FILE *fout = fopen(filename, "w");
    if (fout == NULL)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i], "Cant Open File %s for write\n", filename);
        return;
    }

    fprintf(fout, "%-5s %-30s %-29s %-9s %-30s\n",
            "ID", "ArtistName", "AlbumName", "TrackNo", "TrackName");

    while (song_list != NULL)
    {
        Song *s = &song_list->song;
        fprintf(fout, "%-5d %-30s %-29s %-9d %-30s\n",
                s->id, s->artist, s->album, s->trackNo, s->track);
        song_list = song_list->next;
    }
    fclose(fout);
}

void PrintSongDetails(const Song_Node *current)
{
    // current - if NULL list is empty
    if (current == NULL)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i], "Current song is undefined\n");
        return;
    }
    for (int i = 0; i < 2; i++)
        fprintf(files[i],
                "song id:%d , artist: %s ,album:%s , track:%s , trackNo: %d\n",
                current->song.id, current->song.artist, current->song.album, current->song.track, current->song.trackNo);
}

void PrintSongList(Song_Node *song_list)
{
    while (song_list != NULL)
    {

        PrintSongDetails(song_list);

        song_list = song_list->next;
    }
}

int ReadInt()
{
    int n;
    while (scanf("%d", &n) != 1)
    {
        scanf("%*[^\n]"); /* throw away the bad input */
        scanf("%*c");     /* throw away the '\n' */
        printf("Invalid input, enter a number: ");
    }
    scanf("%*[^\n]"); /* clean the rest of the line after a good number too */
    scanf("%*c");

    return n;
}

/*
 * ReadString - read one line typed by the user into buf.
 *
 * buf  - where to store the text
 * size - the size of buf (including room for '\0')
 *
 * After the call:
 *   - buf holds the text WITHOUT the '\n'
 *   - if the user only pressed Enter, buf is "" (empty string)
 *   - if the user typed more than size-1 chars, the text is cut,
 *     and the rest of the line is thrown away (nothing is left
 *     in the input for the next read)
 */
void ReadStr(char *buf, int size)
{
    char *nl; /* will point to the '\n' inside buf, if there is one */

    /* fgets reads characters until ONE of these happens:
     *   1. it reads '\n' (the user pressed Enter) - the '\n' IS stored in buf
     *   2. buf is full (size-1 chars were read)   - no '\n' in buf
     *   3. end of input (Ctrl+D / Ctrl+Z)         - fgets returns NULL
     * fgets always adds '\0' at the end of what it read.
     */
    if (fgets(buf, size, stdin) == NULL)
    {
        /* case 3: nothing could be read - return an empty string */
        buf[0] = '\0';
        return;
    }

    /* strchr searches buf for the character '\n'.
     * It returns a pointer to the '\n' if found, or NULL if not found.
     * The '\n' tells us WHY fgets stopped.
     */
    nl = strchr(buf, '\n');

    if (nl != NULL)
    {
        /* case 1: '\n' was found - the WHOLE line fit in buf.
         * Example:  user typed "Avatar" + Enter
         *           buf = "Avatar\n"
         * Replace the '\n' with '\0' to end the string there:
         *           buf = "Avatar"
         * Empty line (only Enter): buf = "\n"  ->  buf = ""
         * Nothing is left in the input.
         */
        *nl = '\0';
    }
    else
    {
        /* case 2: no '\n' - buf filled up before the end of the line.
         * Example:  size = 31, user typed 40 chars + Enter
         *           buf   = first 30 chars (already ends with '\0')
         *           input still holds: last 10 chars + '\n'
         * If we don't remove them, the NEXT read gets them instead of
         * waiting for the user. So we throw them away:
         */
        scanf("%*[^\n]"); /* skip all chars up to the '\n' (* = don't store) */
        scanf("%*c");     /* skip the '\n' itself                           */
    }
    trimLeft(buf);
    trimRight(buf);
}

int PrintMenuAndChoose()
{

    while (true)
    {

        for (int i = 0; i < 2; i++)
            fprintf(files[i], "Menu:\n1.Play 2.Next 3.Prev 4.Search 5.Add 6.Delete 7.Sort 8.Shuffle 0.Exit: ");
        int i = ReadInt();

        if (i >= 0 && i <= 8)
        {
            return i;
        }

        for (int i = 0; i < 2; i++)
            fprintf(files[i], "Invalid Input ! please enter a number from 0 to 8 ");
        // and try again
    }
}

const Song_Node *NextSong(const Song_Node *current)
{
    if (current == NULL)
        return NULL;
    if (current->next == NULL)
    {
        return current; // stayin on last song
    }
    current = current->next;
    return current;
}

const Song_Node *PrevSong(const Song_Node *current)
{
    if (current == NULL)
        return NULL;
    if (current->prev == NULL)
    {
        return current; // stayin on first song
    }
    current = current->prev;
    return current;
}

char *GetName(const Song *song, int selection)
{
    switch (selection)
    {
    case BY_ARTIST_NAME:
        return song->artist;
    case BY_ALBUM_NAME:
        return song->album;
    case BY_TRACK_NAME:
        return song->track;

    default:
        return song->artist;
    }
}

Song_Node *SearchSongByAnyImpl(Song_Node *song_list, char *name, int selection)
{ // search by id only

    while (song_list != NULL)
    {
        const char * the_name = GetName(&song_list->song, selection);

        if (strcmpi(the_name, name) == 0)
        {
            return song_list;
        }

        song_list = song_list->next;
    }

    return NULL; // not found
}

Song_Node *SearchByAnyAndDisplay(Song_Node *song_list, const char *name, int selection)
{ // search by id only

    Song_Node *first = SearchSongByAnyImpl(song_list, name, selection);
    if (first != NULL)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i], "Found these songs:\n");
        Song_Node *next = first;

        while (next != NULL)
        {
            PrintSongDetails(next);
            next = next->next; // skip this one

            if (next != NULL)
            {
                next = SearchSongByAnyImpl(next, name, selection);
            }
        }
    }

    return first;
}

Song_Node *SearchByArtistName(Song_Node *song_list)
{ // search by id only

    char name[200];

    while (true)
    {

        for (int i = 0; i < 2; i++)
            fprintf(files[i], "enter song name(enter for exit) :");

        ReadStr(name, 200);

        if (strlen(name) == 0)
        {
            return NULL;
        }
        break;
    }

    return SearchByAnyAndDisplay(song_list, name, BY_ARTIST_NAME);
}


Song_Node *SearchByAlbumName(Song_Node *song_list)
{ // search by id only

    char name[200];

    while (true)
    {

        for (int i = 0; i < 2; i++)
            fprintf(files[i], "enter album name(enter for exit) :");

        ReadStr(name, 200);

        if (strlen(name) == 0)
        {
            return NULL;
        }
        break;
    }

    return SearchByAnyAndDisplay(song_list, name, BY_ALBUM_NAME);
}

Song_Node *SearchByTrackName(Song_Node *song_list)
{ // search by id only

    char name[200];

    while (true)
    {

        for (int i = 0; i < 2; i++)
            fprintf(files[i], "enter track name(enter for exit) :");

        ReadStr(name, 200);

        if (strlen(name) == 0)
        {
            return NULL;
        }
        break;
    }

    return SearchByAnyAndDisplay(song_list, name, BY_TRACK_NAME);
}
Song_Node *SearchSong(Song_Node *song_list)
{
    int slection = 0;
    while (true)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i],
                    "Please enter search by selection: %d artist name,  %d album name , %d to search by track name(-1 for exit)\n ",
                BY_ARTIST_NAME, BY_ALBUM_NAME, BY_TRACK_NAME);
                
        slection = ReadInt();
        if (slection == -1)
        {
            return NULL; // bug
        }
        break;
    }

    Song_Node *result = NULL;
    switch (slection)
    {

    case 1:
        result = SearchByArtistName(song_list);
        break;

    case 2:
        result = SearchByAlbumName(song_list);
        break;
    case 3:
        result = SearchByTrackName(song_list);
        break;
    default:

        for (int i = 0; i < 2; i++)
            fprintf(files[i], "please choose currectly");
    }

    if (result == NULL)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i], "Song not found\n");
    }

    return result;
}
bool GetNewSongDetails(Song_Node *new_song)
{
    // return false if user wnat to abort
    // otherwise loop till valid input

    // dummy

    Song *song = &new_song->song;

    for (int i = 0; i < 2; i++)
        fprintf(files[i], "Please enter song ID:(-1 to exit) ");

    song->id = ReadInt();
    if (song->id == -1)
        return false;
    for (int i = 0; i < 2; i++)
        fprintf(files[i], "Please enter artist name:");
    ReadStr(song->artist, NAME_LEN);
    for (int i = 0; i < 2; i++)
        fprintf(files[i], "Please enter Album name:");
    ReadStr(song->album, NAME_LEN);
    for (int i = 0; i < 2; i++)
        fprintf(files[i], "Please enter track number: ");
    song->trackNo = ReadInt();
    for (int i = 0; i < 2; i++)
        fprintf(files[i], "Please enter a track name:");
    ReadStr(song->track, NAME_LEN);

    return true;
}

Song_Node *SearchSongByID(Song_Node *song_list, int id)
{ // search by id only

    while (song_list != NULL)
    {

        if (song_list->song.id == id)
        {
            return song_list;
        }

        song_list = song_list->next;
    }

    return NULL; // not found
}

Song_Node *AddSong(Song_Node *song_list)
{

    // story of the function:
    // 2. create node
    // 1. get new song details, exit if null
    // 3. Check if ID is not duplication
    // 3. Add it to the list
    // 4  rewrite the file

    Song_Node *new_song = CreateNode(); // ✅

    if (!GetNewSongDetails(new_song))
    {
        FreeList(new_song);
        return song_list;
    }

    // todo search by ID, if found ignore and retunr
    // TBD

    Song_Node *already = SearchSongByID(song_list, new_song->song.id);
    if (already != NULL)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i], "!!!Song with id %d already exist, ignoring!!!\n", already->song.id);
        FreeList(new_song);
        return song_list;
    }

    song_list = AddNode(song_list, new_song); // ✅

    WriteSongFile(PLAYLIST_FILE_NAME, song_list);
    for (int i = 0; i < 2; i++)
        fprintf(files[i], "List after addition:\n");

    return song_list;
}

Song_Node *DeleteSong(Song_Node *song_list)
{
    Song_Node *deletelist = song_list;
    int id = 0;

    while (true)
    {

        for (int i = 0; i < 2; i++)
            fprintf(files[i], "enter song id for deletion(-1 for exit) :");

        id = ReadInt();

        if (id == -1)
        {
            return song_list;
        }
        break;
    }
    while (deletelist != NULL)
    {
        if (deletelist->song.id == id)
        {
            if (deletelist->prev == NULL)
            {
                song_list = deletelist->next;
                // thisd also handel the case d->next == NULL
            }
            else
            {
                // thisd also handel the case d->next == NULL
                deletelist->prev->next = deletelist->next;
            }
            if (deletelist->next != NULL)
            {
                deletelist->next->prev = deletelist->prev;
            }
            deletelist->next = NULL;
            FreeList(deletelist);
            break;
        }
        else
        {
            deletelist = deletelist->next;
        }
    }
    if (deletelist == NULL)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i], "cant found song  id %d \n", id);
    }
    else
    {
        WriteSongFile(PLAYLIST_FILE_NAME, song_list);
        for (int i = 0; i < 2; i++)
            fprintf(files[i], "List after deletion:\n");
        PrintSongList(song_list);
    }

    return song_list;
}

Song_Node *SortByArtistName(Song_Node *song_list)
{

    int length = ListLenght(song_list);

    for (int i = length - 1; i >= 1; i--)
    {
        Song_Node *current = song_list;
        for (int j = 1; j <= i; j++)
        {
            char *artist_1 = current->song.artist;
            char *artist_2 = current->next->song.artist;
            if (strcmp(artist_1, artist_2) > 0)
            {
                Song temp = current->song;
                current->song = current->next->song;
                current->next->song = temp;
            }
            current = current->next;
        }
    }

    return song_list;
}

Song_Node *SortByAlbumName(Song_Node *song_list)
{

    int length = ListLenght(song_list);

    for (int i = length - 1; i >= 1; i--)
    {
        Song_Node *current = song_list;
        for (int j = 1; j <= i; j++)
        {
            char *artist_1 = current->song.album;
            char *artist_2 = current->next->song.album;
            if (strcmp(artist_1, artist_2) > 0)
            {
                Song temp = current->song;
                current->song = current->next->song;
                current->next->song = temp;
            }
            current = current->next;
        }
    }

    return song_list;
}

Song_Node *SortByTrackName(Song_Node *song_list)
{

    int length = ListLenght(song_list);

    for (int i = length - 1; i >= 1; i--)
    {
        Song_Node *current = song_list;
        for (int j = 1; j <= i; j++)
        {
            char *artist_1 = current->song.track;
            char *artist_2 = current->next->song.track;
            if (strcmp(artist_1, artist_2) > 0)
            {
                Song temp = current->song;
                current->song = current->next->song;
                current->next->song = temp;
            }
            current = current->next;
        }
    }

    return song_list;
}

Song_Node *SortPlaylist(Song_Node *song_list)
{
    int sort = 0;
    while (true)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i], "Please enter 1 to sort by artist name,  2 to sort by album name , 3 to sort by track name(-1 for exit)\n ");
        sort = ReadInt();
        if (sort == -1)
        {
            return song_list;
        }
        break;
    }

    switch (sort)
    {

    case 1:
        song_list = SortByArtistName(song_list);
        break;

    case 2:
        song_list = SortByAlbumName(song_list);
        break;
    case 3:
        song_list = SortByTrackName(song_list);
        break;
    default:

        for (int i = 0; i < 2; i++)
            fprintf(files[i], "please choose currectly");
    }

    return song_list;
}

Song_Node *ShuffelList(Song_Node *song_list)
{

    int length = ListLenght(song_list);

    for (int i = (length - 1) * 5; i >= 1; i--)
    {
        Song_Node *current = song_list;
        for (int j = 1; j <= length - 1; j++)
        {

            if (rand() % 2)
            {
                Song temp = current->song;
                current->song = current->next->song;
                current->next->song = temp;
            }
            current = current->next;
        }
    }

    return song_list;
}

int main()
{

    FILE *log_file = OpenLogFile(LOG_FILE_NAME);
    if (log_file == NULL)
    {
        printf("Cant Open log file %s. aborting ... \n", LOG_FILE_NAME);
        return 1; // exit main
    }
    files[0] = stdout;

    files[1] = log_file;
    // from this point log() can be called

    for (int i = 0; i < 2; i++)
        fprintf(files[i], "========== Programa started by the GREAT DROR\n");

    Song_Node *song_list = NULL;
    bool success = LoadSongs(PLAYLIST_FILE_NAME, &song_list);

    if (!success)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i], ("Cant Open Playlist file\n"));

        fclose(files[1]);
        return 1;
    }
    PrintSongList(song_list);
    const Song_Node *current = song_list;

    srand(time(NULL));

    int menu_selection = -1;

    while (menu_selection != 0)
    {
        for (int i = 0; i < 2; i++)
            fprintf(files[i], "Current song:");
        PrintSongDetails(current);
        menu_selection = PrintMenuAndChoose();
        switch (menu_selection)
        {
        case 0:
            break; // while will be terminated
        case 1:
            for (int i = 0; i < 2; i++)
                fprintf(files[i], "Plaing song:");
            PrintSongDetails(current);
            break; // continue the while
        case 2:
            current = NextSong(current);
            break;
        case 3:
            current = PrevSong(current);
            break;
        case 4:
        {
            Song_Node *search_result = SearchSong(song_list);
            if (search_result != NULL)
            {
                current = search_result;
            }
            break;
        }
        case 5:
            song_list = AddSong(song_list);
            PrintSongList(song_list);
            if (current == NULL)
            {                        // was NULL due to empty list
                current = song_list; // first song
            }
            break;
        case 6:
        {
            int saved_current = -1;
            if (current != NULL)
            {
                saved_current = current->song.id;
            }
            song_list = DeleteSong(song_list);
            if (saved_current != -1)
            {
                current = SearchSongByID(song_list, saved_current);
                if (current == NULL)
                {
                    current = song_list; // first song
                }
            }

            break;
        }
        case 7:
            song_list = SortPlaylist(song_list);
            PrintSongList(song_list);
            break;
        case 8:
            song_list = ShuffelList(song_list);
            PrintSongList(song_list);
            break;

        default:
            // internal SW error , handled by inner function
            // try again
        }
    }

    FreeList(song_list);
    fclose(files[1]);
}

/*check argc -&gt; if no file name: print usage, exit
load songs from file
open log file
current = first song
loop:
show current song + menu
read choice
switch (choice) -&gt; call ONE function per option
until choice == 0
free list, close files*/