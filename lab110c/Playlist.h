#ifndef PLAYLIST_H
#define PLAYLIST_H
#include <string>

using std::string;

class PlaylistNode {
 private:
  string uniqueID;
  string songName;
  string artistName;
  int songLength;
  PlaylistNode* nextNodePtr;

 public:
  PlaylistNode();
  PlaylistNode(string id, string song, string artist, int length);
  ~PlaylistNode();
  void InsertAfter(PlaylistNode* newNode);
  void SetNext(PlaylistNode* nextNode);
  string GetID() const;
  string GetSongName() const;
  string GetArtistName() const;
  int GetSongLength() const;
  PlaylistNode* GetNext() const;
  void PrintPlaylistNode() const;

};

class Playlist {
 private:
  PlaylistNode* head = nullptr;
  PlaylistNode* tail = nullptr;
 public:
  Playlist();
  ~Playlist();
  void OutputPlaylist(string title) const;
  void AddSong(string id, string songName, string artist, int songLength);
  void RemoveSong(string id);
  void ChangePos(int oldPos, int newPos);
  void SongsByArtist(string artist) const;
  int TotalTime() const;
};
#endif

