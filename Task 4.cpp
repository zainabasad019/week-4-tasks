#include <bits/stdc++.h>
using namespace std;

struct Song {
    int id, duration;      // seconds
    string title, artist;
    Song *prev, *next;
    Song(int i, string t, string a, int d)
        : id(i), title(t), artist(a), duration(d), prev(nullptr), next(nullptr) {}
};

class Playlist {
    Song *head, *tail, *current;
    int nextID;

public:
    Playlist() : head(nullptr), tail(nullptr), current(nullptr), nextID(1) {}
    ~Playlist() { clear(); }

    // Add song
    void addSong(string t, string a, int d) {
        Song* s = new Song(nextID++, t, a, d);
        if (!head) head = tail = s;
        else { tail->next = s; s->prev = tail; tail = s; }
        if (!current) current = head;
    }

    // Delete by ID
    bool deleteById(int id) {
        for (Song* p = head; p; p = p->next)
            if (p->id == id) { remove(p); return true; }
        return false;
    }

    // Delete by Title
    bool deleteByTitle(string t) {
        for (Song* p = head; p; p = p->next)
            if (p->title == t) { remove(p); return true; }
        return false;
    }

    // Search
    Song* searchById(int id) {
        for (Song* p = head; p; p = p->next) if (p->id == id) return p;
        return nullptr;
    }
    Song* searchByTitle(string t) {
        for (Song* p = head; p; p = p->next) if (p->title == t) return p;
        return nullptr;
    }

    // Display
    void displayForward() {
        if (!head) { cout << "Playlist empty.\n"; return; }
        for (Song* p = head; p; p = p->next) print(p);
    }
    void displayBackward() {
        if (!tail) { cout << "Playlist empty.\n"; return; }
        for (Song* p = tail; p; p = p->prev) print(p);
    }

    // Navigation
    void playNext() {
        if (current && current->next) current = current->next;
        nowPlaying();
    }
    void playPrev() {
        if (current && current->prev) current = current->prev;
        nowPlaying();
    }
    void nowPlaying() {
        if (current) { cout << "Now Playing -> "; print(current); }
        else cout << "No song playing.\n";
    }

    // File operations
    void save(string fname) {
        ofstream f(fname);
        for (Song* p = head; p; p = p->next)
            f << p->id << "\t" << p->title << "\t" << p->artist << "\t" << p->duration << "\n";
        cout << "Saved to " << fname << "\n";
    }
    void load(string fname) {
        ifstream f(fname);
        if (!f) { cout << "File not found.\n"; return; }
        clear();
        string t,a; int id,d;
        while (f >> id >> ws && getline(f,t,'\t') && getline(f,a,'\t') && f >> d) {
            addSong(t,a,d);
        }
        cout << "Loaded from " << fname << "\n";
    }

    // Shuffle
    void shuffle() {
        vector<Song*> v;
        for (Song* p = head; p; p = p->next) v.push_back(p);
        random_shuffle(v.begin(), v.end());
        if (v.empty()) return;
        head = v[0]; head->prev = nullptr;
        for (size_t i=0;i<v.size();i++) {
            v[i]->next = (i+1<v.size()?v[i+1]:nullptr);
            v[i]->prev = (i? v[i-1]:nullptr);
        }
        tail = v.back(); current = head;
        cout << "Playlist shuffled.\n";
    }

    // Sort
    void sortByTitle() { sortBy([](Song* a, Song* b){return a->title<b->title;}); }
    void sortByArtist(){ sortBy([](Song* a, Song* b){return a->artist<b->artist;}); }

private:
    void clear() { while(head) remove(head); }
    void remove(Song* s) {
        if(s->prev) s->prev->next=s->next; else head=s->next;
        if(s->next) s->next->prev=s->prev; else tail=s->prev;
        if(current==s) current=s->next?s->next:s->prev;
        delete s;
    }
    void print(Song* s) {
        cout << "["<<s->id<<"] "<<s->title<<" - "<<s->artist
             <<" ("<<s->duration/60<<":"<<setw(2)<<setfill('0')<<s->duration%60<<")\n";
    }
    template<typename F> void sortBy(F cmp) {
        vector<Song*> v; for(Song* p=head;p;p=p->next) v.push_back(p);
        sort(v.begin(), v.end(), cmp);
        if(v.empty()) return;
        head=v[0]; head->prev=nullptr;
        for(size_t i=0;i<v.size();i++){
            v[i]->next=(i+1<v.size()?v[i+1]:nullptr);
            v[i]->prev=(i? v[i-1]:nullptr);
        }
        tail=v.back(); current=head;
        cout<<"Playlist sorted.\n";
    }
};

// ---------- Menu ----------
int main() {
    Playlist pl;
    pl.addSong("Imagine","John Lennon",183);
    pl.addSong("Bohemian Rhapsody","Queen",354);

    while(true){
        cout<<"\n1.Add  2.DelID  3.DelTitle  4.SearchID  5.SearchTitle\n"
              "6.ShowF 7.ShowB 8.Next 9.Prev 10.Now\n"
              "11.Save 12.Load 13.Shuffle 14.SortTitle 15.SortArtist 0.Exit\n> ";
        int c; if(!(cin>>c)) break; cin.ignore();
        if(c==0) break;
        string t,a,f; int id,d;
        switch(c){
            case 1: cout<<"Title:"; getline(cin,t);
                    cout<<"Artist:"; getline(cin,a);
                    cout<<"Duration(sec):"; cin>>d; cin.ignore();
                    pl.addSong(t,a,d); break;
            case 2: cout<<"ID:"; cin>>id; cin.ignore();
                    cout<<(pl.deleteById(id)?"Deleted\n":"Not found\n"); break;
            case 3: cout<<"Title:"; getline(cin,t);
                    cout<<(pl.deleteByTitle(t)?"Deleted\n":"Not found\n"); break;
            case 4: cout<<"ID:"; cin>>id; cin.ignore();
                    if(auto s=pl.searchById(id)) pl.nowPlaying(); else cout<<"Not found\n"; break;
            case 5: cout<<"Title:"; getline(cin,t);
                    if(auto s=pl.searchByTitle(t)) pl.nowPlaying(); else cout<<"Not found\n"; break;
            case 6: pl.displayForward(); break;
            case 7: pl.displayBackward(); break;
            case 8: pl.playNext(); break;
            case 9: pl.playPrev(); break;
            case 10: pl.nowPlaying(); break;
            case 11: cout<<"File:"; getline(cin,f); pl.save(f); break;
            case 12: cout<<"File:"; getline(cin,f); pl.load(f); break;
            case 13: pl.shuffle(); break;
            case 14: pl.sortByTitle(); break;
            case 15: pl.sortByArtist(); break;
        }
    }
    cout<<"Goodbye!\n";
}
