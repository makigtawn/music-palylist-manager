#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <limits>

using namespace std;

//  NODE 
struct Song {   //doubly linked list; data, pointer to next node, pointer to prev node 
    string title;
    Song* next;
    Song* prev;

    Song(string t) : title(t), next(nullptr), prev(nullptr) {}
};

//  PLAYLIST 
class Playlist {
private:  // Only class functions can access these variables.
    Song* head; 
    Song* tail; 
    Song* current;  

    stack<Song*> history; // stores played songs, LIFO(last played first returned)
    queue<Song*> upcoming;// stores queued songs,FIFO(first added first played)

public: // Functions accessible from outside class.
    Playlist() : head(nullptr), tail(nullptr), current(nullptr) {}  //constructor, initial empty state

    ~Playlist() {  //destructor, Runs automatically when object is destroyed. purpose- for free memory
        Song* temp = head;   //start traversal
        while (temp) { //loop through it
            Song* next = temp->next; //save next node
            delete temp;
            temp = next;
        }
    }

    bool exists(string title) {  // Checks if song already exists.
        Song* temp = head;
        while (temp) {
            if (temp->title == title) return true;
            temp = temp->next;
        }
        return false;
    }

    Song* findSong(string title) {  // to find the song
        Song* temp = head;
        while (temp) {
            if (temp->title == title) return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    void addSong(string title) {   // adds new song
        if (title.empty()) {
            cout << "Invalid title.\n";
            return;
        }

        if (exists(title)) {
            cout << "Duplicate song not allowed.\n";
            return;
        }

        Song* newSong = new Song(title); //dynamic memory allocation for new song

        if (!head) {
            head = tail = newSong;
        } else {
            tail->next = newSong;
            newSong->prev = tail;
            tail = newSong;
        }

        cout << "Song added.\n";
    }

    void removeSong(string title) {  // remove song
        Song* target = findSong(title); 

        if (!target) {
            cout << "Song not found.\n";
            return;
        }

        if (target == current) {
            if (current->next)
                current = current->next;
            else
                current = current->prev;
        }

        if (target == head) head = target->next;
        if (target == tail) tail = target->prev;

        if (target->prev) target->prev->next = target->next;
        if (target->next) target->next->prev = target->prev;

        delete target;
        cout << "Song removed safely.\n";
    }

    void display() { //displays playlist
        if (!head) {
            cout << "Playlist is empty.\n";
            return;
        }

        Song* temp = head;
        cout << "Playlist:\n";
        while (temp) {
            cout << "- " << temp->title;
            if (temp == current) cout << " (current)";
            cout << endl;
            temp = temp->next;
        }
    }

    void playNext() {  //moves to next song
        if (!head) {
            cout << "Playlist empty.\n";
            return;
        }

        if (!current) current = head;
        else if (current->next) current = current->next;
        else {
            cout << "End of playlist.\n";
            return;
        }

        history.push(current); //save history
        cout << "Now playing: " << current->title << endl;
    }

    void playPrevious() {  //uses stack history to play previous
        if (history.size() <= 1) {
            cout << "No previous song.\n";
            return;
        }

        history.pop();
        current = history.top();

        cout << "Now playing: " << current->title << endl;
    }

    void addToQueue(string title) { //add existing song into queue
        Song* s = findSong(title);

        if (!s) {
            cout << "Song must exist in playlist.\n";
            return;
        }

        upcoming.push(s);
        cout << "Added to queue.\n";
    }

    void playFromQueue() { // play from queue
        if (upcoming.empty()) {
            cout << "Queue is empty.\n";
            return;
        }

        current = upcoming.front();
        upcoming.pop();

        history.push(current);

        cout << "Now playing (queue): " << current->title << endl;
    }

    void showCurrent() {  // display current song
        if (!current) {
            cout << "No song is playing.\n";
            return;
        }
        cout << "Current: " << current->title << endl;
    }

    void showQueue() { //display queue
        if (upcoming.empty()) {
            cout << "Queue empty.\n";
            return;
        }

        queue<Song*> temp = upcoming; // we use queue for upcoming songs

        cout << "Upcoming:\n";
        while (!temp.empty()) {
            cout << "- " << temp.front()->title << endl;
            temp.pop();
        }
    }

    void showHistory() {    // copy stack and display safely
        if (history.empty()) {
            cout << "No history.\n";
            return;
        }

        stack<Song*> temp = history;  // we use stack for song history

        cout << "Recently played:\n";
        while (!temp.empty()) {
            cout << "- " << temp.top()->title << endl;
            temp.pop();
        }
    }

    //  sorting (Bubble Sort) 
    void sortPlaylist() {
        if (!head || !head->next) {
            cout << "Nothing to sort.\n";
            return;
        }

        bool swapped; //tracks if swapping happened
        do {
            swapped = false;
            Song* temp = head;

            while (temp->next) {
                if (temp->title > temp->next->title) {  //alphabetical comparision
                    string t = temp->title;
                    temp->title = temp->next->title;
                    temp->next->title = t;
                    swapped = true;
                }
                temp = temp->next;
            }

        } while (swapped);

        cout << "Playlist sorted .\n";
    }
};



//  INPUT 
int getChoice() { // handles safe menu input
    int choice;
    while (true) {
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
        } else {
            cin.ignore();
            return choice;
        }
    }
}

//  main
int main() {
    Playlist p;
    int choice; 
    string title; 

    do {    //menu loop, displays option
	cout<<endl;
cout<<"Music Playlist Manager"<<endl;
cout<<"1. Add song"<<endl;
cout<<"2. Remove Song"<<endl;
cout<<"3. Display Playlist"<<endl;
cout<<"4. Play Next"<<endl;
cout<<"5. Play Previous"<<endl;
cout<<"6. Add to Queue"<<endl;
cout<<"7. Play from Queue"<<endl;
cout<<"8. Show Current"<<endl;
cout<<"9. Show Queue"<<endl;
cout<<"10. Show History"<<endl;
cout<<"11. Sort Playlist"<<endl;
cout<<"0. Exit \n"<<endl;

        choice = getChoice(); //get user choice

        switch (choice) { // menu control structure; we use switch, efficient than if-else
            case 1: //each case handles one feature
                cout << "Title: ";
                getline(cin, title);  //reads full sentence
                p.addSong(title);
                break;

            case 2:
                cout << "Title: ";
                getline(cin, title);
                p.removeSong(title);
                break;

            case 3:
                p.display();
                break;

            case 4:
                p.playNext();
                break;

            case 5:
                p.playPrevious();
                break;

            case 6:
                cout << "Title: ";
                getline(cin, title);
                p.addToQueue(title);
                break;

            case 7:
                p.playFromQueue();
                break;

            case 8:
                p.showCurrent();
                break;

            case 9:
                p.showQueue();
                break;

            case 10:
                p.showHistory();
                break;

            case 11:
                p.sortPlaylist();
                break;

            case 0:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid option.\n";
        }

    } while (choice != 0); //the loop will continue until user enter 0.

    return 0;
}
