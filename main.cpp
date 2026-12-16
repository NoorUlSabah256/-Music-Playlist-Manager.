#include <iostream>
#include <string>
#include <limits>
#include <chrono>
#include <cctype>
using namespace std;

struct Song {
    int id; string title, artist; int duration;
    Song(int i=0, string t="", string a="", int d=0):id(i),title(t),artist(a),duration(d){}
};
string lowerText(string s){ for(char &c:s)c=(char)tolower((unsigned char)c); return s; }
void showSong(const Song& s){ cout<<"ID: "<<s.id<<" | "<<s.title<<" - "<<s.artist<<" | "<<s.duration/60<<":"<<(s.duration%60<10?"0":"")<<s.duration%60<<"\n"; }
int readInt(const string& prompt,int low=numeric_limits<int>::min(),int high=numeric_limits<int>::max()){
    int x; while(true){ cout<<prompt; if(cin>>x && x>=low && x<=high){cin.ignore(numeric_limits<streamsize>::max(),'\n');return x;} cout<<"Invalid input. Try again.\n"; cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n'); }
}
string readLine(const string& prompt){string s;cout<<prompt;getline(cin,s);return s;}

// SINGLY LINKED LIST: complete song library
struct LibNode { Song data; LibNode* next; LibNode(Song s):data(s),next(nullptr){} };
class Library {
    LibNode *head,*tail; int nextID;
public:
    Library():head(nullptr),tail(nullptr),nextID(1){}
    ~Library(){while(head){LibNode*t=head;head=head->next;delete t;}}
    int add(string title,string artist,int sec){Song s(nextID++,title,artist,sec);LibNode*n=new LibNode(s);if(!head)head=tail=n;else{tail->next=n;tail=n;}return s.id;}
    Song* find(int id){for(LibNode*p=head;p;p=p->next)if(p->data.id==id)return &p->data;return nullptr;}
    bool erase(int id,Song& removed){LibNode*p=head,*prev=nullptr;while(p&&p->data.id!=id){prev=p;p=p->next;}if(!p)return false;removed=p->data;if(prev)prev->next=p->next;else head=p->next;if(tail==p)tail=prev;delete p;return true;}
    void restore(const Song&s){LibNode*n=new LibNode(s);if(!head)head=tail=n;else{tail->next=n;tail=n;}if(s.id>=nextID)nextID=s.id+1;}
    int count(){int n=0;for(LibNode*p=head;p;p=p->next)n++;return n;}
    Song** toArray(){int n=count();Song**a=new Song*[n];int i=0;for(LibNode*p=head;p;p=p->next)a[i++]=&p->data;return a;}
    void display(){if(!head){cout<<"Library is empty.\n";return;}for(LibNode*p=head;p;p=p->next)showSong(p->data);}
};

// STACK: play history and undo records
template<class T> struct StackNode{T data;StackNode*next;StackNode(T d):data(d),next(nullptr){}};
template<class T> class Stack{
    StackNode<T>*topNode;
public:
    Stack():topNode(nullptr){} ~Stack(){T temp;while(pop(temp)){} }
    void push(T x){StackNode<T>*n=new StackNode<T>(x);n->next=topNode;topNode=n;}
    bool pop(T&x){if(!topNode)return false;StackNode<T>*t=topNode;x=t->data;topNode=t->next;delete t;return true;}
    bool empty()const{return topNode==nullptr;}
    void displayHistory(){if(!topNode){cout<<"No playback history.\n";return;}int i=1;for(StackNode<T>*p=topNode;p;p=p->next)cout<<i++<<". "<<p->data.title<<" - "<<p->data.artist<<"\n";}
};
struct UndoRecord { Song song; string playlistNames[50]; int playlistCount; UndoRecord():playlistCount(0){} };

// QUEUE: songs selected for Play Next
struct QNode{int id;QNode*next;QNode(int x):id(x),next(nullptr){}};
class SongQueue{
    QNode*frontNode,*rearNode;
public:
    SongQueue():frontNode(nullptr),rearNode(nullptr){} ~SongQueue(){int x;while(dequeue(x)){} }
    void enqueue(int id){QNode*n=new QNode(id);if(!rearNode)frontNode=rearNode=n;else{rearNode->next=n;rearNode=n;}}
    bool dequeue(int&id){if(!frontNode)return false;QNode*t=frontNode;id=t->id;frontNode=t->next;if(!frontNode)rearNode=nullptr;delete t;return true;}
    void removeID(int id){while(frontNode&&frontNode->id==id){int x;dequeue(x);}QNode*p=frontNode;while(p&&p->next){if(p->next->id==id){QNode*t=p->next;p->next=t->next;if(rearNode==t)rearNode=p;delete t;}else p=p->next;}}
    void display(Library&lib){if(!frontNode){cout<<"Play Next queue is empty.\n";return;}for(QNode*p=frontNode;p;p=p->next){Song*s=lib.find(p->id);if(s)showSong(*s);}}
};

// DOUBLY + CIRCULAR LINKED LISTS: playlist and repeat navigation
struct DNode{int id;DNode*prev,*next;DNode(int x):id(x),prev(nullptr),next(nullptr){}};
struct CNode{int id;CNode*next;CNode(int x):id(x),next(nullptr){}};
class Playlist{
    string name;DNode*head,*tail,*current;CNode*circleHead;int size;
    void clearCircle(){if(!circleHead)return;CNode*p=circleHead->next;while(p!=circleHead){CNode*t=p;p=p->next;delete t;}delete circleHead;circleHead=nullptr;}
    void rebuildCircle(){clearCircle();CNode*ctail=nullptr;for(DNode*p=head;p;p=p->next){CNode*n=new CNode(p->id);if(!circleHead)circleHead=ctail=n;else{ctail->next=n;ctail=n;}}if(ctail)ctail->next=circleHead;}
public:
    Playlist(string n=""):name(n),head(nullptr),tail(nullptr),current(nullptr),circleHead(nullptr),size(0){}
    ~Playlist(){while(head){DNode*t=head;head=head->next;delete t;}clearCircle();}
    string getName()const{return name;} int getSize()const{return size;}
    bool contains(int id){for(DNode*p=head;p;p=p->next)if(p->id==id)return true;return false;}
    bool add(int id){if(contains(id))return false;DNode*n=new DNode(id);if(!head)head=tail=current=n;else{tail->next=n;n->prev=tail;tail=n;}size++;rebuildCircle();return true;}
    bool remove(int id){DNode*p=head;while(p&&p->id!=id)p=p->next;if(!p)return false;DNode*replacement=p->next?p->next:p->prev;if(current==p)current=replacement;if(p->prev)p->prev->next=p->next;else head=p->next;if(p->next)p->next->prev=p->prev;else tail=p->prev;delete p;size--;if(!head)current=nullptr;rebuildCircle();return true;}
    void display(Library&lib){cout<<"Playlist: "<<name<<"\n";bool any=false;for(DNode*p=head;p;p=p->next){Song*s=lib.find(p->id);if(s){showSong(*s);any=true;}}if(!any)cout<<"No available songs.\n";}
    void displayReverse(Library&lib){for(DNode*p=tail;p;p=p->prev){Song*s=lib.find(p->id);if(s)showSong(*s);}}
    Song* currentSong(Library&lib){if(!current)return nullptr;return lib.find(current->id);}
    Song* next(Library&lib,bool repeat){
        if(!current)return nullptr;
        if(current->next)current=current->next;
        else if(repeat&&circleHead){CNode*c=circleHead;while(c->id!=current->id)c=c->next;c=c->next;for(DNode*p=head;p;p=p->next)if(p->id==c->id){current=p;break;}}
        else return nullptr;
        return currentSong(lib);
    }
    Song* previous(Library&lib,bool repeat){
        if(!current)return nullptr;
        if(current->prev)current=current->prev;
        else if(repeat&&circleHead){CNode*c=circleHead,*previousCircle=nullptr;do{if(c->next->id==current->id){previousCircle=c;break;}c=c->next;}while(c!=circleHead);if(previousCircle)for(DNode*p=head;p;p=p->next)if(p->id==previousCircle->id){current=p;break;}}
        else return nullptr;
        return currentSong(lib);
    }
    void selectFirst(){current=head;}
    void recordMembership(UndoRecord&r){if(r.playlistCount<50)r.playlistNames[r.playlistCount++]=name;}
};

class PlaylistManager{
    Playlist**items;int used,capacity;
public:
    PlaylistManager():used(0),capacity(2){items=new Playlist*[capacity];}
    ~PlaylistManager(){for(int i=0;i<used;i++)delete items[i];delete[]items;}
    void create(string name){for(int i=0;i<used;i++)if(lowerText(items[i]->getName())==lowerText(name)){cout<<"A playlist with that name already exists.\n";return;}if(used==capacity){capacity*=2;Playlist**b=new Playlist*[capacity];for(int i=0;i<used;i++)b[i]=items[i];delete[]items;items=b;}items[used++]=new Playlist(name);cout<<"Playlist created.\n";}
    int count()const{return used;} Playlist*get(int i){return i>=0&&i<used?items[i]:nullptr;}
    void displayNames(){if(!used)cout<<"No playlists created.\n";for(int i=0;i<used;i++)cout<<i+1<<". "<<items[i]->getName()<<"\n";}
    bool erase(int index){if(index<0||index>=used)return false;delete items[index];for(int i=index;i<used-1;i++)items[i]=items[i+1];used--;return true;}
    void removeSongEverywhere(int id){for(int i=0;i<used;i++)items[i]->remove(id);}
    void restoreMembership(const UndoRecord&r,int id){for(int j=0;j<r.playlistCount;j++)for(int i=0;i<used;i++)if(items[i]->getName()==r.playlistNames[j])items[i]->add(id);}
    void recordMemberships(UndoRecord&r){for(int i=0;i<used;i++)if(r.playlistCount<50&&items[i]->getSize()>0){/* checked below by caller's song ID */}}
    void recordSongMemberships(UndoRecord&r,int id){for(int i=0;i<used;i++)if(items[i]->contains(id))items[i]->recordMembership(r);}
};

// SORTING: manually implemented algorithms
bool beforeSong(Song*a,Song*b,int field){if(field==1)return lowerText(a->title)<lowerText(b->title);if(field==2)return lowerText(a->artist)<lowerText(b->artist);return a->duration<b->duration;}
long long comparisons=0;
bool cmp(Song*a,Song*b,int f){comparisons++;return beforeSong(a,b,f);}
void bubbleSort(Song**a,int n,int f){for(int i=0;i<n-1;i++)for(int j=0;j<n-i-1;j++)if(cmp(a[j+1],a[j],f)){Song*t=a[j];a[j]=a[j+1];a[j+1]=t;}}
void selectionSort(Song**a,int n,int f){for(int i=0;i<n-1;i++){int m=i;for(int j=i+1;j<n;j++)if(cmp(a[j],a[m],f))m=j;Song*t=a[i];a[i]=a[m];a[m]=t;}}
void insertionSort(Song**a,int n,int f){for(int i=1;i<n;i++){Song*key=a[i];int j=i-1;while(j>=0&&cmp(key,a[j],f)){a[j+1]=a[j];j--;}a[j+1]=key;}}
void mergeParts(Song**a,Song**tmp,int l,int m,int r,int f){int i=l,j=m+1,k=l;while(i<=m&&j<=r){if(cmp(a[i],a[j],f))tmp[k++]=a[i++];else tmp[k++]=a[j++];}while(i<=m)tmp[k++]=a[i++];while(j<=r)tmp[k++]=a[j++];for(i=l;i<=r;i++)a[i]=tmp[i];}
void mergeRec(Song**a,Song**tmp,int l,int r,int f){if(l>=r)return;int m=(l+r)/2;mergeRec(a,tmp,l,m,f);mergeRec(a,tmp,m+1,r,f);mergeParts(a,tmp,l,m,r,f);}
void mergeSort(Song**a,int n,int f){if(n<2)return;Song**tmp=new Song*[n];mergeRec(a,tmp,0,n-1,f);delete[]tmp;}
void sortMenu(Library&lib){int n=lib.count();if(!n){cout<<"Library is empty.\n";return;}int f=readInt("Sort by 1.Title 2.Artist 3.Duration: ",1,3);cout<<"1.Bubble 2.Selection 3.Insertion 4.Merge 5.Compare all: ";int choice=readInt("Choice: ",1,5);string names[4]={"Bubble sort","Selection sort","Insertion sort","Merge sort"};for(int k=0;k<4;k++){if(choice!=5&&choice!=k+1)continue;Song**a=lib.toArray();comparisons=0;auto start=chrono::high_resolution_clock::now();if(k==0)bubbleSort(a,n,f);if(k==1)selectionSort(a,n,f);if(k==2)insertionSort(a,n,f);if(k==3)mergeSort(a,n,f);auto end=chrono::high_resolution_clock::now();auto us=chrono::duration_cast<chrono::microseconds>(end-start).count();cout<<"\n"<<names[k]<<" | Comparisons: "<<comparisons<<" | Time: "<<us<<" microseconds\n";for(int i=0;i<n;i++)showSong(*a[i]);delete[]a;}}
void searchMenu(Library&lib){if(!lib.count()){cout<<"Library is empty.\n";return;}int c=readInt("1.Linear search by title 2.Linear search by artist 3.Binary search by exact title: ",1,3);string key=lowerText(readLine("Enter search text: "));if(c==3){int n=lib.count();Song**a=lib.toArray();comparisons=0;mergeSort(a,n,1);int lo=0,hi=n-1,found=-1;while(lo<=hi){int mid=(lo+hi)/2;comparisons++;string v=lowerText(a[mid]->title);if(v==key){found=mid;break;}if(v<key)lo=mid+1;else hi=mid-1;}cout<<"Binary search comparisons (including sorting): "<<comparisons<<"\n";if(found>=0)showSong(*a[found]);else cout<<"Song not found.\n";delete[]a;return;}bool found=false;Song**a=lib.toArray();int n=lib.count();for(int i=0;i<n;i++){string v=lowerText(c==1?a[i]->title:a[i]->artist);if(v.find(key)!=string::npos){showSong(*a[i]);found=true;}}if(!found)cout<<"No match found.\n";delete[]a;}

int main(){Library library;PlaylistManager playlists;SongQueue queue;Stack<Song>history;Stack<UndoRecord>undo;int selected=-1;bool repeat=false;cout<<"========== MUSIC PLAYLIST MANAGER ==========\n";
while(true){
cout<<"\n"
    <<"1.  Add song\n"
    <<"2.  Display library\n"
    <<"3.  Delete song\n"
    <<"4.  Undo deletion\n"
    <<"5.  Create playlist\n"
    <<"6.  List playlists\n"
    <<"7.  Select playlist\n"
    <<"8.  Add song to selected playlist\n"
    <<"9.  Remove song from selected playlist\n"
    <<"10. Display playlist\n"
    <<"11. Next song\n"
    <<"12. Previous song\n"
    <<"13. Toggle repeat\n"
    <<"14. Play Next queue: add\n"
    <<"15. Play queued song\n"
    <<"16. Show queue\n"
    <<"17. Play history\n"
    <<"18. Search\n"
    <<"19. Sort and compare\n"
    <<"20. Delete playlist\n"
    <<"0.  Exit\n";
int ch=readInt("Choose: ",0,20);
if(ch==0)break;
if(ch==1){string t=readLine("Song title: "),a=readLine("Artist: ");int d=readInt("Duration in seconds: ",1);int id=library.add(t,a,d);cout<<"Song added with ID "<<id<<".\n";}
else if(ch==2)library.display();
else if(ch==3){int id=readInt("Song ID to delete: ",1);Song s;if(library.erase(id,s)){UndoRecord r;r.song=s;playlists.recordSongMemberships(r,id);undo.push(r);queue.removeID(id);playlists.removeSongEverywhere(id);cout<<"Deleted. Use Undo deletion to restore the song and its playlist memberships.\n";}else cout<<"Song ID not found.\n";}
else if(ch==4){UndoRecord r;if(undo.pop(r)){library.restore(r.song);playlists.restoreMembership(r,r.song.id);cout<<"Restored: ";showSong(r.song);}else cout<<"Nothing to undo.\n";}
else if(ch==5){string n=readLine("Playlist name: ");if(n.empty())cout<<"Name cannot be empty.\n";else playlists.create(n);}
else if(ch==6)playlists.displayNames();
else if(ch==7){playlists.displayNames();if(playlists.count()){selected=readInt("Select playlist number: ",1,playlists.count())-1;playlists.get(selected)->selectFirst();cout<<"Selected "<<playlists.get(selected)->getName()<<".\n";}}
else if(ch==8){if(!playlists.get(selected)){cout<<"Select a playlist first.\n";continue;}int id=readInt("Song ID to add: ",1);if(!library.find(id))cout<<"Song not found in library.\n";else if(!playlists.get(selected)->add(id))cout<<"Song already in playlist.\n";else cout<<"Added to playlist.\n";}
else if(ch==9){if(!playlists.get(selected)){cout<<"Select a playlist first.\n";continue;}int id=readInt("Song ID to remove: ",1);cout<<(playlists.get(selected)->remove(id)?"Removed.\n":"Song not in playlist.\n");}
else if(ch==10){if(playlists.get(selected))playlists.get(selected)->display(library);else cout<<"Select a playlist first.\n";}
else if(ch==11){int qid; if(queue.dequeue(qid)){Song*s=library.find(qid);if(s){history.push(*s);cout<<"Playing queued song: ";showSong(*s);}else cout<<"Queued song is no longer in the library.\n";}else if(playlists.get(selected)){Song*s=playlists.get(selected)->next(library,repeat);if(s){history.push(*s);cout<<"Now playing: ";showSong(*s);}else cout<<"No next song.\n";}else cout<<"Select a playlist or add songs to Play Next.\n";}
else if(ch==12){if(!playlists.get(selected))cout<<"Select a playlist first.\n";else{Song*s=playlists.get(selected)->previous(library,repeat);if(s){history.push(*s);cout<<"Now playing: ";showSong(*s);}else cout<<"No previous song.\n";}}
else if(ch==13){repeat=!repeat;cout<<"Repeat mode is "<<(repeat?"ON":"OFF")<<".\n";}
else if(ch==14){int id=readInt("Song ID to put next: ",1);if(library.find(id)){queue.enqueue(id);cout<<"Added to Play Next queue.\n";}else cout<<"Song not found.\n";}
else if(ch==15){int id;if(queue.dequeue(id)){Song*s=library.find(id);if(s){history.push(*s);cout<<"Playing queued song: ";showSong(*s);}else cout<<"Song no longer exists.\n";}else cout<<"Queue is empty.\n";}
else if(ch==16)queue.display(library);
else if(ch==17)history.displayHistory();
else if(ch==18)searchMenu(library);
else if(ch==19)sortMenu(library);
else if(ch==20){if(!playlists.count())cout<<"No playlists to delete.\n";else{playlists.displayNames();int x=readInt("Playlist number to delete: ",1,playlists.count())-1;playlists.erase(x);if(selected==x)selected=-1;else if(selected>x)selected--;cout<<"Playlist deleted.\n";}}
}
cout<<"Thank you for using Music Playlist Manager!\n";return 0;}
