#include "Playlist.h"
#include <iostream>
#include <string>
using std::cout;
using std::endl;

PlaylistNode::PlaylistNode() : uniqueID("none"), songName("none"), artistName("none"), songLength(0), nextNodePtr(0)  {} //default constructor
PlaylistNode::PlaylistNode(string id, string song, string artist, int length) : uniqueID(id), songName(song), artistName(artist), songLength(length), nextNodePtr(nullptr) {} // parameterized constructor
PlaylistNode::~PlaylistNode(){}// destructor

void PlaylistNode::InsertAfter(PlaylistNode* node) { // sets node's next to current node next and current node next to node
  node->SetNext(this->GetNext()); 
  this->SetNext(node); 
}
void PlaylistNode:: SetNext(PlaylistNode* node){ // updates next node pointer
  nextNodePtr = node;
}
PlaylistNode* PlaylistNode:: GetNext() const {
  return nextNodePtr;
}
string PlaylistNode:: GetID() const { 
  return uniqueID;
}
string PlaylistNode:: GetSongName() const {
  return songName;
}
string PlaylistNode:: GetArtistName() const {
  return artistName;
}
int PlaylistNode:: GetSongLength() const {
  return songLength;
}
void PlaylistNode::PrintPlaylistNode() const { // prints node attributes
  cout << "Unique ID: " << uniqueID << endl;
  cout << "Song Name: " << songName << endl;
  cout << "Artist Name: " << artistName << endl;
  cout << "Song Length (in seconds): " << songLength << endl;
}

Playlist::Playlist() : head(nullptr), tail(nullptr) {} //constructor

Playlist::~Playlist() { // destructor
    PlaylistNode* currNode = head;
    while (currNode != nullptr) {
        PlaylistNode* tempNode = currNode;  // stores current node
        currNode = currNode->GetNext(); 
        delete tempNode;                  
    }
}

void Playlist:: OutputPlaylist(string title) const { // displays playlist
  cout << title << " - OUTPUT FULL PLAYLIST" << endl;
  int count = 1;
  if(head == nullptr){
    cout << "Playlist is empty" << endl;
    cout << endl;
  } else {
    PlaylistNode* currNode = head;
    while (currNode != nullptr){
      cout << count << "." << endl;
      ++count;
      currNode -> PrintPlaylistNode();
      cout << endl;
      currNode = currNode -> GetNext();
    }
  }
}

void Playlist::AddSong(string uniqueID, string songName, string artistName, int songLength) {
  PlaylistNode* newNode = new PlaylistNode(uniqueID, songName, artistName, songLength); // creates a new playlist node and adds to linked list

  if (head == nullptr) {
    head = newNode;
    tail = newNode;
  } else {
    tail->SetNext(newNode); 
    tail = newNode;
  }
}

void Playlist::RemoveSong(string id) {
  if (head == nullptr) { //linked list is empty
    cout << "Playlist is empty" << endl;
    return;
  }

  PlaylistNode* prevNode = nullptr;
  PlaylistNode* currNode = head;

  while (currNode != nullptr && currNode->GetID() != id) { // find matching song 
    prevNode = currNode;
    currNode = currNode->GetNext();
  }

  if (currNode == nullptr) { //not in the linked list
    cout << "Song not found!" << endl;
    return;
  }

  if (currNode == head) { //updates head if song is at the head
    head = currNode->GetNext();
  } else {
    prevNode->SetNext(currNode->GetNext()); // skip current node
  }

  if (currNode == tail) { // updates tail if songs at the tail
    tail = prevNode;
  }

  cout << '\"' << currNode->GetSongName() << '"' << " removed." << endl;
  delete currNode; 
}

void Playlist::ChangePos(int oldPos, int newPos) {
    if (oldPos == newPos || head == nullptr || head == tail) {
        cout << "Invalid position change." << endl;
        return;
    }

    PlaylistNode* prevNode = nullptr;
    PlaylistNode* currNode = head;

    // find  node at oldpos
    for (int i = 1; i < oldPos && currNode != nullptr; ++i) {
        prevNode = currNode;
        currNode = currNode->GetNext();
    }

    if (currNode == nullptr) { // node not found
        cout << "Song not found at position " << oldPos << endl;
        return;
    }

    // remove from old position
    if (prevNode == nullptr) { // node at the head
        head = currNode->GetNext();
    } else {
        prevNode->SetNext(currNode->GetNext());
    }

    if (currNode == tail) { // updates tail
        tail = prevNode;
    }

    if (newPos <= 1) { // insert at head
        currNode->SetNext(head);
        head = currNode;
        cout << '"' << currNode->GetSongName() << '"' << " moved to position 1" << endl;
    } else {
        PlaylistNode* tempNode = head;
        // find the new position node
        for (int i = 1; i < newPos - 1 && tempNode != nullptr; ++i) {
            tempNode = tempNode->GetNext();
        }

        // if newpos not found
        if (tempNode == nullptr) {
            // insert at the end 
            tail->SetNext(currNode);
            tail = currNode;
            tail->SetNext(nullptr);
            cout << '"' << currNode->GetSongName() << '"' << " moved to the end of the playlist" << endl;
        } else {
            currNode->SetNext(tempNode->GetNext());
            tempNode->SetNext(currNode);
            cout << '"' << currNode->GetSongName() << '"' << " moved to position " << newPos << endl;
        }
    }

    // make sure that the tail points to the last node
    if (currNode->GetNext() == nullptr) {
        tail = currNode;
    }
}

void Playlist::SongsByArtist(string artist) const {
  bool found = false;
  int count = 1;
  PlaylistNode* node = head;
  while (node != nullptr) { // going through list and finding artist name
    if (node->GetArtistName() == artist) {
      if(!found){
        cout << "OUTPUT SONGS BY SPECIFIC ARTIST" << endl;
        cout << "Enter artist's name:" << endl; 
        cout << endl;
        found = true;
      }
      cout << count << "." << endl;
      node->PrintPlaylistNode();
      cout << endl;
    }
    count++;
    node = node->GetNext();
  }
}

int Playlist::TotalTime() const {
  int total = 0;
  PlaylistNode* node = head;

  while (node != nullptr) { // going through list adding up song times
    total += node->GetSongLength();
    node = node->GetNext();
  }

  return total;
}



//pop front
'''

if(head == nullptr){
  throw std::runtime_error("nothing to pop")
}
if(head == tail){ // test this to see if right

  delete head;
  head = tail = nullptr
}
victim = head;
head = head -> next;
delete victim;

'''

//push end

'''
Node* newNode = new Node(value);
if(head == nullptr){
  head = tail = newNode;
} else {}
  tail -> next = newNode;
  tail = newNode; 
}
'''






























//pop front
if(head == nullptr){
  throw std::runtime_error("nothing to pop");
}
if(head == tail){
  delete head;
  head = nullptr;
  tail = nullptr;
}
node* victim = head;
head = head->next;
delete victim;


//push end
node* newNode = new node(value);
if(head == tail == nullptr){
  head == tail == newNode;
} else {
  tail -> next = newNode;
  tail = newNode;
}


