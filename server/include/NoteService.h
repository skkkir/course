#ifndef NOTE_SERVICE_H
#define NOTE_SERVICE_H

#include "Protocol.h"
#include <string>

using namespace std;

class NoteService {
public:
    Response createNote(int userId, const string& title, const string& content);
    Response getNotes(int userId);
    Response getNote(int userId, int noteId);
    Response updateNote(int userId, int noteId, const string& title, const string& content);
    Response deleteNote(int userId, int noteId);
    Response getNoteStats(int userId);
};

#endif
