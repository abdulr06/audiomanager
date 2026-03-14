#include <iostream>
#include <string>
#include <sstream>

using namespace std;

// Define the structure for a song node
struct Node {
    int songId;
    string songName;
    string artistName;
    int duration;
    int playCount;
    Node* next;
    Node* prev;
};

class PlaylistManager {
private:
    Node* head;
    Node* tail;
    Node* currentSong;
    int playlistSize;

public:
    PlaylistManager() {
        head = nullptr;
        tail = nullptr;
        currentSong = nullptr;
        playlistSize = 0;
    }

    ~PlaylistManager() {
        if (head == nullptr) return;
        Node* current = head;
        
        // Loop through and delete all nodes to free memory
        do {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        } while (current != head);
    }

    void addSong(int id, string name, string artist, int duration) {
        // Check if the song ID already exists
        if (head != nullptr) {
            Node* current = head;
            do {
                if (current->songId == id) {
                    cout << "Song already exists.\n";
                    return;
                }
                current = current->next;
            } while (current != head);
        }

        // Create the new song node
        Node* newSong = new Node;
        newSong->songId = id;
        newSong->songName = name;
        newSong->artistName = artist;
        newSong->duration = duration;
        newSong->playCount = 0;

        // Insert the new song into the circular doubly linked list
        if (head == nullptr) {
            head = newSong;
            tail = newSong;
            newSong->next = newSong;
            newSong->prev = newSong;
        } else {
            tail->next = newSong;
            newSong->prev = tail;
            newSong->next = head;
            head->prev = newSong;
            tail = newSong;
        }
        
        playlistSize++;
        cout << "Song added.\n";
    }

    void removeSong(int id) {
        if (head == nullptr) {
            cout << "Playlist is empty.\n";
            return;
        }

        Node* current = head;
        bool foundSong = false;

        // Search for the song by its ID
        do {
            if (current->songId == id) {
                foundSong = true;
                break;
            }
            current = current->next;
        } while (current != head);

        if (!foundSong) {
            cout << "Not found.\n";
            return;
        }

        // Update the currently playing song if we remove it
        if (currentSong == current) {
            if (playlistSize == 1) {
                currentSong = nullptr;
            } else {
                currentSong = current->next;
            }
        }

        // Remove the node from the list and fix the connections
        if (playlistSize == 1) {
            head = nullptr;
            tail = nullptr;
        } else {
            current->prev->next = current->next;
            current->next->prev = current->prev;
            if (current == head) head = current->next;
            if (current == tail) tail = current->prev;
        }

        delete current;
        playlistSize--;
        cout << "Song removed.\n";
    }

    void playSong(int id) {
        if (head == nullptr) {
            cout << "Playlist is empty.\n";
            return;
        }

        Node* current = head;
        bool foundSong = false;

        // Find the specific song to play
        do {
            if (current->songId == id) {
                foundSong = true;
                break;
            }
            current = current->next;
        } while (current != head);

        if (!foundSong) {
            cout << "Not found.\n";
            return;
        }

        currentSong = current;
        cout << "Playing: " << currentSong->songName << "\n";
    }

    void playNext() {
        if (currentSong == nullptr) {
            cout << "No song is currently playing.\n";
            return;
        }
        
        currentSong = currentSong->next;
        cout << "Playing: " << currentSong->songName << "\n";
    }

    void playPrevious() {
        if (currentSong == nullptr) {
            cout << "No song is currently playing.\n";
            return;
        }
        
        currentSong = currentSong->prev;
        cout << "Playing: " << currentSong->songName << "\n";
    }

    void moveSongAfter(int idA, int idB) {
        if (head == nullptr) {
            cout << "Not found.\n";
            return;
        }

        Node* targetSongA = nullptr;
        Node* targetSongB = nullptr;
        Node* current = head;

        // Locate both songs in the playlist
        do {
            if (current->songId == idA) targetSongA = current;
            if (current->songId == idB) targetSongB = current;
            current = current->next;
        } while (current != head);

        if (targetSongA == nullptr || targetSongB == nullptr) {
            cout << "Not found.\n";
            return;
        }

        // Check if the move is invalid or unnecessary
        if (idA == idB || playlistSize < 2 || targetSongB->next == targetSongA) {
            cout << "Move ignored.\n";
            return;
        }

        // First, extract song A from its current position
        targetSongA->prev->next = targetSongA->next;
        targetSongA->next->prev = targetSongA->prev;
        if (targetSongA == head) head = targetSongA->next;
        if (targetSongA == tail) tail = targetSongA->prev;

        // Next, insert song A right after song B
        targetSongA->next = targetSongB->next;
        targetSongA->prev = targetSongB;
        targetSongB->next->prev = targetSongA;
        targetSongB->next = targetSongA;

        // Update the tail if song A becomes the last song
        if (targetSongB == tail) tail = targetSongA;

        cout << "Song moved.\n";
    }

    void reversePlaylistSegment(int leftIndex, int rightIndex) {
        // Validate the input range boundaries
        if (leftIndex < 1 || rightIndex > playlistSize || leftIndex >= rightIndex) {
            cout << "Invalid range.\n";
            return;
        }

        // Find the starting node of the segment
        Node* leftNode = head;
        for (int i = 1; i < leftIndex; ++i) {
            leftNode = leftNode->next;
        }

        // Find the ending node of the segment
        Node* rightNode = head;
        for (int i = 1; i < rightIndex; ++i) {
            rightNode = rightNode->next;
        }

        Node* nodeBeforeSegment = leftNode->prev;
        Node* nodeAfterSegment = rightNode->next;
        int segmentLength = rightIndex - leftIndex + 1;

        // Swap the next and prev pointers for each node inside the segment
        Node* current = leftNode;
        for (int i = 0; i < segmentLength; ++i) {
            Node* nextNode = current->next;
            current->next = current->prev;
            current->prev = nextNode;
            current = nextNode;
        }

        // Reconnect the newly reversed segment to the rest of the playlist
        if (segmentLength == playlistSize) {
            head = rightNode;
            tail = leftNode;
        } else {
            nodeBeforeSegment->next = rightNode;
            rightNode->prev = nodeBeforeSegment;

            leftNode->next = nodeAfterSegment;
            nodeAfterSegment->prev = leftNode;

            if (leftIndex == 1) head = rightNode;
            if (rightIndex == playlistSize) tail = leftNode;
        }

        cout << "Segment reversed.\n";
    }

    void jumpForward(int steps) {
        if (steps < 0) {
            cout << "Invalid jump.\n";
            return;
        }
        if (currentSong == nullptr) {
            cout << "No song is currently playing.\n";
            return;
        }

        // Move forward by the given number of steps
        for (int i = 0; i < steps; ++i) {
            currentSong = currentSong->next;
        }
        
        cout << "Playing: " << currentSong->songName << "\n";
    }

    void printCurrentState() {
        cout << "Playlist:";
        
        // Print all songs starting from the head
        if (head != nullptr) {
            Node* current = head;
            do {
                cout << " " << current->songName;
                current = current->next;
            } while (current != head);
        }
        cout << "\n";

        cout << "Current: ";
        if (currentSong == nullptr) {
            cout << "None\n";
        } else {
            cout << currentSong->songName << "\n";
        }
    }
};

int main() {
    PlaylistManager myPlaylist;
    string userCommand;

    // Read commands from standard input until we receive EXIT
    while (cin >> userCommand) {
        if (userCommand == "ADD") {
            int songIdInput;
            int durationInput;
            string songNameInput;
            string artistNameInput;

            cin >> songIdInput >> songNameInput >> artistNameInput >> durationInput;
            myPlaylist.addSong(songIdInput, songNameInput, artistNameInput, durationInput);

        } else if (userCommand == "REMOVE") {
            int targetId;
            cin >> targetId;
            myPlaylist.removeSong(targetId);

        } else if (userCommand == "PLAY") {
            int targetId;
            cin >> targetId;
            myPlaylist.playSong(targetId);

        } else if (userCommand == "NEXT") {
            myPlaylist.playNext();

        } else if (userCommand == "PREV") {
            myPlaylist.playPrevious();

        } else if (userCommand == "MOVE_AFTER") {
            int songIdA;
            int songIdB;
            cin >> songIdA >> songIdB;
            myPlaylist.moveSongAfter(songIdA, songIdB);

        } else if (userCommand == "REVERSE_SEGMENT") {
            int leftBoundary;
            int rightBoundary;
            cin >> leftBoundary >> rightBoundary;
            myPlaylist.reversePlaylistSegment(leftBoundary, rightBoundary);

        } else if (userCommand == "JUMP") {
            int jumpSteps;
            cin >> jumpSteps;
            myPlaylist.jumpForward(jumpSteps);

        } else if (userCommand == "PRINT") {
            myPlaylist.printCurrentState();

        } else if (userCommand == "EXIT") {
            cout << "Exiting. Goodbye!\n";
            break;

        } else {
            cout << "Invalid command.\n";
        }
    }
    return 0;
}
