#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <mongoc/mongoc.h>  // MongoDB C driver header

struct node{
    char str[1000];
    struct node *prev;
    struct node*next;
}*head=NULL;

// MongoDB variables
mongoc_client_t *client;
mongoc_collection_t *collection;
bson_error_t error;

// Function prototypes
void initializeMongoDB();
void cleanupMongoDB();
int authenticateUser();
void registerUser();
int loginUser();
void play();
void display();
void deleteSong();
void clearInputBuffer();

// Function to clear the input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Initialize MongoDB connection
void initializeMongoDB() {
    mongoc_init();
    client = mongoc_client_new("mongodb://localhost:27017/");
    if (!client) {
        fprintf(stderr, "Failed to create client.\n");
        exit(EXIT_FAILURE);
    }
    
    collection = mongoc_client_get_collection(client, "music_playlist_db", "users");
    if (!collection) {
        fprintf(stderr, "Failed to get collection.\n");
        mongoc_client_destroy(client);
        mongoc_cleanup();
        exit(EXIT_FAILURE);
    }
}

// Clean up MongoDB resources
void cleanupMongoDB() {
    mongoc_collection_destroy(collection);
    mongoc_client_destroy(client);
    mongoc_cleanup();
}

// Register a new user
void registerUser() {
    char username[100];
    char password[100];
    
    printf("Enter username: ");
    scanf("%s", username);
    clearInputBuffer();
    
    printf("Enter password: ");
    scanf("%s", password);
    clearInputBuffer();
    
    bson_t *query = bson_new();
    BSON_APPEND_UTF8(query, "username", username);
    
    bson_t *opts = BCON_NEW("limit", BCON_INT64(1));
    mongoc_cursor_t *cursor = mongoc_collection_find_with_opts(collection, query, opts, NULL);
    const bson_t *doc;
    bool found = false;
    
    if (mongoc_cursor_next(cursor, &doc)) {
        found = true;
    }
    
    mongoc_cursor_destroy(cursor);
    bson_destroy(query);
    bson_destroy(opts);
    
    if (found) {
        printf("Username already exists. Please choose another.\n");
        return;
    }
    
    bson_t *user = bson_new();
    BSON_APPEND_UTF8(user, "username", username);
    BSON_APPEND_UTF8(user, "password", password);
    
    if (!mongoc_collection_insert(collection, MONGOC_INSERT_NONE, user, NULL, &error)) {
        fprintf(stderr, "Insert failed: %s\n", error.message);
    } else {
        printf("User registered successfully.\n");
    }
    
    bson_destroy(user);
}

// Login user
int loginUser() {
    char username[100];
    char password[100];
    
    printf("Enter username: ");
    scanf("%s", username);
    clearInputBuffer();
    
    printf("Enter password: ");
    scanf("%s", password);
    clearInputBuffer();
    
    bson_t *query = bson_new();
    BSON_APPEND_UTF8(query, "username", username);
    
    bson_t *opts = BCON_NEW("limit", BCON_INT64(1));
    mongoc_cursor_t *cursor = mongoc_collection_find_with_opts(collection, query, opts, NULL);
    const bson_t *doc;
    bool found = false;
    const char *stored_password = NULL;
    
    if (mongoc_cursor_next(cursor, &doc)) {
        found = true;
        bson_iter_t iter;
        if (bson_iter_init_find(&iter, doc, "password")) {
            stored_password = bson_iter_utf8(&iter, NULL);
        }
    }
    
    mongoc_cursor_destroy(cursor);
    bson_destroy(query);
    bson_destroy(opts);
    
    if (!found) {
        printf("User not found.\n");
        return 0;
    }
    
    if (strcmp(stored_password, password) == 0) {
        printf("Login successful. Welcome, %s!\n", username);
        return 1;
    } else {
        printf("Incorrect password.\n");
        return 0;
    }
}

// Authenticate user (register or login)
int authenticateUser() {
    int auth_choice;
    while(1) {
        printf("\n1. Register\n2. Login\n3. Exit\nEnter your choice: ");
        scanf("%d", &auth_choice);
        clearInputBuffer();
        
        switch(auth_choice) {
            case 1:
                registerUser();
                break;
            case 2:
                if(loginUser()) {
                    return 1;
                }
                break;
            case 3:
                printf("Exiting program.\n");
                cleanupMongoDB();
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
}

struct node *create(struct node *head){

    int num;
    char s[1000];
    struct node *newnode,*last=NULL;
    printf("Enter the number of songs to be inserted in the playlist:");
    scanf("%d",&num);
    clearInputBuffer();
    if(num==0) return NULL;
    for(int i=0;i<num;i++){
        printf("Enter the song name:");
        fgets(s, 1000, stdin);
        s[strcspn(s, "\n")] = '\0'; // Remove newline
        newnode=(struct node*)malloc(sizeof(struct node));
        if(!newnode){
            printf("Memory allocation failed.\n");
            return head;
        }
        strcpy(newnode->str,s);
        if(head==NULL){
            head=newnode;
            newnode->prev=newnode->next=newnode;
        }else{
            last=head->prev;
            newnode->next=head;
            newnode->prev=last;
            last->next=newnode;
            head->prev=newnode;
        }
    }
    printf("Created a playlist with %d songs\n",num);
    return head;
}

void insertBegin(char s[1000]){
    struct node *newnode=(struct node*)malloc(sizeof(struct node));
    if(!newnode){
        printf("Memory allocation failed!\n");
        return;
    }
    strcpy(newnode->str,s);
    if(head==NULL){
        head=newnode;
        newnode->next=newnode->prev=newnode;
    }else{
        struct node *last=head->prev;
        newnode->next=head;
        newnode->prev=last;
        head->prev=newnode;
        last->next=newnode;
        head=newnode;
    }
    printf("Inserted \"%s\" song at the beginning.\n",s);
}

void insertEnd(char s[1000]){
    struct node *newnode=(struct node*)malloc(sizeof(struct node));
    if(!newnode){
        printf("Memory allocation failed!\n");
        return;
    }
    strcpy(newnode->str,s);
    if(head==NULL){
        head=newnode;
        newnode->next=newnode->prev=newnode;
    }else{
        struct node*last=head->prev;
        newnode->next=head;
        newnode->prev=last;
        last->next=newnode;
        head->prev=newnode;
    }
    printf("Inserted \"%s\" song at the end.\n",s);
}

void insertAfterSong(char s[1000],char newsong[1000]){
    struct node *temp=head;
    if(head==NULL){
        printf("Playlist is empty.\n");
        return;
    }
    struct node *start=head;
    do{
        if(strcmp(temp->str,s)==0)break;
        temp=temp->next;
    }while(temp!=start);
    if(temp==start && strcmp(temp->str,s)!=0){
        printf("Song \"%s\" not found in the playlist.\n",s);
        return;
    }
    struct node *newnode=(struct node*)malloc(sizeof(struct node));
    if(!newnode){
        printf("Memory allocation failed.\n");
        return;
    }
    strcpy(newnode->str,newsong);
    newnode->next=temp->next;
    newnode->prev=temp;
    if(temp->next!=NULL){
        temp->next->prev=newnode;
    }
    temp->next=newnode;
    printf("Song \"%s\" inserted after the song \"%s\" successfully ",newsong,s);
}

void deleteSong() {
    char song[1000];
    if(head == NULL) {
        printf("Playlist is empty. Cannot delete songs.\n");
        return;
    }
    
    printf("Enter the song name to delete: ");
    fgets(song, 1000, stdin);
    song[strcspn(song, "\n")] = '\0'; // Remove newline
    
    struct node *temp = head;
    struct node *start = head;
    struct node *prev_node = NULL;
    struct node *next_node = NULL;
    
    do {
        if(strcmp(temp->str, song) == 0) {
            prev_node = temp->prev;
            next_node = temp->next;
            
            // If it's the only node in the list
            if(temp->next == temp) {
                head = NULL;
            } else {
                prev_node->next = next_node;
                next_node->prev = prev_node;
                
                // If we're deleting the head, update head
                if(temp == head) {
                    head = next_node;
                }
            }
            
            free(temp);
            printf("Song \"%s\" deleted successfully.\n", song);
            return;
        }
        temp = temp->next;
    } while(temp != start);
    
    printf("Song \"%s\" not found in the playlist.\n", song);
}

void play(){
    struct node *current=head;
    int choice;
    int loopCount=0; // Changed to track loop count
    if(head==NULL){
        printf("Playlist is empty. Cannot play songs.\n");
        return;
    }
    printf("\n----Song Player----\n");
    current=head;
    while(1){
        printf("\nCurrently Playing: %s\n",current->str);
        printf("Options:\n");
        printf("1. Play Next Song\n2. Play Previous Song\n3.Continue playing Until End\n");
        printf("4.Looping from start: %s\n5. Exit Player\nEnter your choice: ",loopCount>0?"ON":"OFF");
        scanf("%d",&choice);
        clearInputBuffer();
        switch(choice){
            case 1:
                if(loopCount==0 && current->next==head){
                    printf("Reached end of playlist. Enable loop to continue.\n");
                }else{
                    current=current->next;
                    printf("Now playing: %s\n",current->str);
                    
                    // Check if we completed a full cycle
                    if(loopCount>0 && current==head) {
                        loopCount--;
                        if(loopCount>0) {
                            printf("Playlist looped. %d loops remaining.\n", loopCount);
                        } else {
                            printf("Playlist completed all loops. Looping will now stop.\n");
                        }
                    }
                }
                break;
            
            case 2:
                current=current->prev;
                printf("Now playing: %s\n",current->str);
                break;
            case 3:
                printf("Playing until the end of the playlist:\n");
                struct node *start = current;
                do {
                    printf("Now Playing: %s\n", current->str);
                    current = current->next;
                } while (current != start);
                printf("Reached the end of the playlist.\n");
                break;
            case 4:
                if(loopCount>0) {
                    loopCount=0;
                    printf("Looping is now OFF.\n");
                } else {
                    printf("Enter the number of times to loop the playlist: ");
                    scanf("%d", &loopCount);
                    clearInputBuffer();
                    if(loopCount>0) {
                        printf("Looping is now ON for %d loops.\n", loopCount);
                    } else {
                        printf("Invalid loop count. Looping remains OFF.\n");
                        loopCount=0;
                    }
                }
                break;
            case 5:
                printf("Exiting song player.\n");
                return;
            default:
                printf("Invalid choice.Please enter a valid option(1-5).\n");  
        }
    }
}

void display(){
    if(head==NULL){
        printf("Playlist is empty.\n");
        return;
    }
    struct node *temp=head;
    printf("Songs of The Playlist:\n");
    int i=1;
    do{
        printf("%d). %s\n",i++,temp->str);
        temp=temp->next;
    }while(temp!=head);
}

int main(){
    // Initialize MongoDB
    initializeMongoDB();
    
    // Authenticate user
    printf("=== Music Playlist Manager ===\n");
    if (!authenticateUser()) {
        cleanupMongoDB();
        return 1;
    }
    
    int choice;
    while(1){
        printf("\n1.Create a playlist\n2.Insertion of songs\n3.Play the Playlist\n4.Display the songs in the playlist\n5.Delete a song\n6.Exit\n\nEnter the choice: ");
        scanf("%d",&choice);
        clearInputBuffer();
        switch(choice){
            case 1:
                head=create(head);
                break;
            case 2:
                int sub;
                char song[1000],nsong[1000];
                printf("1.Insertion at the beginning\n2.Insertion at the end\n3.Insertion after a specific song\nEnter the choice:");
                scanf("%d",&sub);
                clearInputBuffer();
                switch(sub){
                    case 1:
                        printf("Enter the song to be inserted:");
                        fgets(song, 1000, stdin);
                        song[strcspn(song, "\n")] = '\0';
                        insertBegin(song);
                        break;
                    case 2:
                        printf("Enter the song to be inserted:");
                        fgets(song, 1000, stdin);
                        song[strcspn(song, "\n")] = '\0';
                        insertEnd(song);
                        break;
                    case 3:
                        printf("Enter the specific song:");
                        fgets(song, 1000, stdin);
                        song[strcspn(song, "\n")] = '\0';
                        printf("Enter the new song:");
                        fgets(nsong, 1000, stdin);
                        nsong[strcspn(nsong, "\n")] = '\0';
                        insertAfterSong(song,nsong);
                        break;
                    default:
                        printf("Invalid Choice.\n");
                }
                break;
            case 3:
                play();
                break;
            case 4:
                display();
                break;
            case 5:
                deleteSong();
                break;
            case 6:
                printf("exiting program.\n");
                cleanupMongoDB();
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}
