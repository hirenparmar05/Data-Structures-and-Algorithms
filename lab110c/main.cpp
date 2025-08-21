#include <iostream>
#include <limits>

#include "Playlist.h"

using std::cin;
using std::cout;
using std::endl;
using std::getline;
using std::numeric_limits;
using std::string;
using std::streamsize;

void PrintMenu(const string& title) {
   cout << title << " PLAYLIST MENU" << endl;
   cout << "a - Add song" << endl;
   cout << "d - Remove song" << endl;
   cout << "c - Change position of song" << endl;
   cout << "s - Output songs by specific artist" << endl;
   cout << "t - Output total time of playlist (in seconds)" << endl;
   cout << "o - Output full playlist" << endl;
   cout << "q - Quit" << endl;
   cout << endl;
   cout << "Choose an option:" << endl;
}


int main() {
    string title;
    string command;

    cout << "Enter playlist's title:" << endl;
    if (getline(cin, title)) { // checks if input is successful
      cout << endl;
    } else {
      cout << "input error" << endl; 
    }
    

    Playlist* playlistObj = new Playlist(); // creates new object
    PrintMenu(title);

    while (cin >> command && command != "q") {
      cin.ignore(numeric_limits<streamsize>::max(), '\n');

      string uniqueID;
      string songName;
      string artistName;
      int songLength;

      if (command == "a") { // prompts parameters for AddSong function
        cout << "ADD SONG" << endl;
        cout << "Enter song's unique ID:" << endl;
        getline(cin, uniqueID);
        cout << "Enter song's name:" << endl;
        getline(cin, songName);
        cout << "Enter artist's name:" << endl;
        getline(cin, artistName);
        cout << "Enter song's length (in seconds):" << endl;
        cin >> songLength;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear newline from input
        playlistObj->AddSong(uniqueID, songName, artistName, songLength);
        cout << endl;
      }
      else if (command == "d") { // remove song option
        cout << "REMOVE SONG" << endl;
        cout << "Enter song's unique ID:" << endl;
        getline(cin, uniqueID);
        playlistObj->RemoveSong(uniqueID);
        cout << endl;
      }
      else if (command == "c") { // changing postion option
        cout << "CHANGE POSITION OF SONG" << endl;
        int oldPos, newPos;
        cout << "Enter song's current position:" << endl;
        cin >> oldPos;
        cout << "Enter new position for song:" << endl;
        cin >> newPos;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        playlistObj->ChangePos(oldPos, newPos);
        cout << endl;
      }
      else if (command == "s") { // songs by specific artist option
        //cout << "OUTPUT SONGS BY SPECIFIC ARTIST" << endl;
        //cout << "Enter artist's name:" << endl;
        getline(cin, artistName);
        playlistObj->SongsByArtist(artistName);
      }
      else if (command == "t") { // total time option
        cout << "OUTPUT TOTAL TIME OF PLAYLIST (IN SECONDS)" << endl;
        cout << "Total time: " << playlistObj->TotalTime() << " seconds" << endl;
        cout << endl;
      }
      else if (command == "o") { //displays whole playlist
        playlistObj->OutputPlaylist(title);
        //cout << endl;

      }
      else { // invalid letter entered
        cout << "Invalid selection." << endl;
      }
      PrintMenu(title); // prints after every command
    }
  delete playlistObj;
  return 0;
}

