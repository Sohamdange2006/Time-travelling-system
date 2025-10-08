#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <sstream>

using namespace std;

struct TreeNode {
    int version_id;
    string content;
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp;
    TreeNode* parent;
    vector<TreeNode*> children;

    TreeNode(int id, const string& str = "", TreeNode* parent_node =nullptr)
        : version_id(id), content(str),snapshot_timestamp(0), parent(parent_node){
        created_timestamp = time(nullptr);
    }
};

template<typename T>
class Heap {
private:
    vector<T> data;
    bool MaxHeap;

    void heapifyUp(int i) {
        if (i ==0) return;
        int parent = (i-1)/2;
        if ((MaxHeap && data[i] >data[parent]) || (!MaxHeap && data[i]< data[parent])) 
        {
            swap(data[i], data[parent]);
            heapifyUp(parent);
        }
    }

    void heapifyDown(int i) {
        int left = 2*i+1;
        int right = 2*i+2;
        int idx = i;
        int sz = data.size();
        if (left < sz && ((MaxHeap && data[left] > data[idx]) || (!MaxHeap && data[left] < data[idx]))) 
        {
            idx = left;
        }
        if (right < sz && ((MaxHeap && data[right] > data[idx]) || (!MaxHeap && data[right] < data[idx]))) 
        {
            idx = right;
        }
        if (idx != i) 
        {
            swap(data[i], data[idx]);
            heapifyDown(idx);
        }
    }

public:
    Heap(bool maxHeap = true) : MaxHeap(maxHeap) {}
    void push(const T& value) {
        data.push_back(value);
        heapifyUp((int)data.size() -1);
    }
    T pop() {
        if (data.empty()) {
            cout << "Error : Heap is empty" <<"\n";
            return T();
        }
        T result = data[0];
        data[0] = data.back();
        data.pop_back();
        if (!data.empty()) {
            heapifyDown(0);
        }
        return result;
    }
    bool empty() const {
        return data.empty();
    }
    int size() const {
        return (int)data.size();
    }
};
int getHash(int key, int tableSize) {
    if (key < 0) key = -key;
    return key % tableSize;
}
int getHash(const string& key, int tableSize) {
    int hash_value = 0;
    for (size_t i = 0; i < key.length(); i++) {
        hash_value = (hash_value*43+ static_cast<unsigned char>(key[i])) % tableSize;
    }
    return hash_value;
}
template<typename Key, typename Value>
class HashMap {
private:
    struct HashEntry {
        Key key;
        Value value;
        HashEntry* next;

        HashEntry(const Key& k, const Value& v) : key(k), value(v), next(nullptr) {}
    };
    static const int TABLE_SIZE=151;
    HashEntry* table[TABLE_SIZE];
    int current_size;
public:
    HashMap() : current_size(0) 
    {
        for (int i = 0; i < TABLE_SIZE; i++) 
        {
            table[i] = nullptr;
        }
    }
    ~HashMap() {
        clear();
    }

    
    void insert(const Key& key, const Value& value) {
        int index = getHash(key, TABLE_SIZE); 
        HashEntry* entry = table[index];
        while (entry != nullptr) {
            if (entry->key == key) {
                entry->value = value;
                return;
            }
            entry = entry->next;
        }
        HashEntry* newEntry = new HashEntry(key, value);
        newEntry->next = table[index];
        table[index] = newEntry;
        current_size++;
    }
    Value* find(const Key& key) {
        int index = getHash(key, TABLE_SIZE);
        HashEntry* entry = table[index];

        while (entry != nullptr) {
            if (entry->key == key) {
                return &entry->value;
            }
            entry = entry->next;
        }
        return nullptr;
    }
    bool contains(const Key& key) const {
        int index = getHash(key, TABLE_SIZE);
        HashEntry* entry = table[index];

        while (entry != nullptr) 
        {
            if (entry->key == key) 
            {
                return true;
            }
            entry = entry->next;
        }
        return false;
    }
    void clear() {
        for (int i = 0; i <TABLE_SIZE; i++) 
        {
            HashEntry* entry = table[i];
            while (entry != nullptr) 
            {
                HashEntry* temp = entry;
                entry = entry->next;
                delete temp;
            }
            table[i] = nullptr;
        }
        current_size = 0;
    }
    int getSize() const 
    {
        return current_size;
    }
};


class File {
private:
    void createNewVersion(const string& NewContent) {
        TreeNode* new_version = new TreeNode(total_versions, NewContent, active_version);
        active_version->children.push_back(new_version);
        active_version = new_version;
        version_map.insert(total_versions, new_version);
        total_versions++;
    }
    void deleteTree(TreeNode* node) {
        if (!node) return;
        for (size_t i =0; i <node->children.size(); i++) {
            deleteTree(node->children[i]);
        }
        delete node;
    }
public:
    TreeNode* root;
    TreeNode* active_version;
    HashMap<int, TreeNode*> version_map;
    int total_versions;
    string filename;
    time_t last_modification_time;

    File(const string& name) : total_versions(1), filename(name) {
        root = new TreeNode(0);
        active_version = root;
        version_map.insert(0, root);
        root->message = "Initial Message";
        root->snapshot_timestamp = time(nullptr);
        last_modification_time = root->created_timestamp;
    }

    ~File() {
        deleteTree(root);
    }
    string getContent() const {
        return active_version->content;
    }
    void insert(const string& InputText) {
        last_modification_time = time(nullptr);
        if (active_version->snapshot_timestamp != 0) 
        {
            createNewVersion(active_version->content + InputText);
        } 
        else 
        {
            active_version->content += InputText;
        }
    }
    bool snapshot(const string& message) {
        if (active_version->snapshot_timestamp != 0) {
            cout << "Error: Version " << active_version->version_id << " is already a snapshot." << "\n";
            return false;
        }
        active_version->message = message;
        active_version->snapshot_timestamp = time(nullptr);
        last_modification_time = active_version->snapshot_timestamp;
        return true;
    }
    void update(const string& NewStr) {
        last_modification_time = time(nullptr);
        if (active_version->snapshot_timestamp != 0) 
        {
            createNewVersion(NewStr);
        } else 
        {
            active_version->content = NewStr;
        }
    }
    vector<pair<int, pair<time_t, string>>> getHistory() const {
        vector<pair<int, pair<time_t, string>>> history;
        TreeNode* current = active_version;
        while (current != nullptr) {
            if (current->snapshot_timestamp != 0) 
            {
                history.push_back({current->version_id, {current->created_timestamp, current->message}});
            }
            current = current->parent;
        }
        return history;
    }
    bool rollback(int version_id =-1) {
        if (version_id ==-1) 
        {
            if (active_version->parent == nullptr) {
                cout << "Error: Parent version to roll back to doesn't exist." << "\n";
                return false;
            }
            active_version = active_version->parent;
        } 
        else 
        {
            TreeNode** version = version_map.find(version_id);
            if (version == nullptr) 
            {
                cout << "Error: Version ID " << version_id << " not found." << "\n";
                return false;
            }
            active_version = *version;
        }
        return true;
    }
    
    
};
class FileSystem {
private:
    HashMap<string, File*> files;
    vector<string> file_list;

    string formatTime(time_t timestamp) const {
        char buffer[100];
        struct tm* timeinfo = localtime(&timestamp);
        if (timeinfo)
        {
            strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
            return string(buffer);
        }
        return "Invalid time";
        
    }

public:
    ~FileSystem() {
        for (string& file_name : file_list) {
            File** f = files.find(file_name);
            if (f) 
            {
                delete *f;
            }
        }
    }
    void showBiggestTrees(int num) {
        Heap<pair<int,string>> h(true);
        for (string& FileName :file_list) 
        {
            File** f = files.find(FileName);
            if (f) 
            {
                h.push({(*f)->total_versions, FileName});
            }
        }
        cout << "Files with most versions :" << "\n";
        for (int i = 0;i <num &&!h.empty();i++) {
            auto top = h.pop();
            cout << top.second << " - " << top.first << " versions\n";
        }
    }
    void showRecentFiles(int num) {
        Heap<pair<time_t,string>> h(true);
        for (string& FileName :file_list) {
            File** f = files.find(FileName);
            if (f) 
            {
                h.push({(*f)->last_modification_time, FileName});
            }
        }
        cout << "Recent files:\n";
        for (int i = 0; i < num && !h.empty(); i++) {
            auto top = h.pop();
            cout << top.second << " - " << formatTime(top.first) << "\n";
        }
    }
    void insertToFile(const string& name, const string& txt) {
        File** f = files.find(name);
        if (!f) 
        {
            cout << "Error: File not found\n"; 
            return; 
        }
        (*f)->insert(txt);
        cout << "Inserted into : " << name << ".\n";
    }
    void createFile(const string& name) {
        if (files.contains(name)) 
        { 
            cout << "Error: File exists\n"; 
            return;
        }
        File* f = new File(name);
        files.insert(name, f);
        file_list.push_back(name);
        cout << "File : " << name << ", created.\n";
    }
    void updateFile(const string& name, const string& txt) {
        File** f = files.find(name);
        if (!f) 
        {
            cout << "Error: File not found\n"; 
            return; 
        }
        (*f)->update(txt);
        cout << "Updated : " << name << ".\n";
    }
    void readFile(const string& name) {
        File** f = files.find(name);
        if (!f) 
        {
            cout << "Error: File not found\n"; 
            return; 
        }
        cout << (*f)->getContent() << "\n";
    }
    void snapshotFile(const string& name, const string& msg) {
        File** f = files.find(name);
        if (!f) 
        { 
            cout << "Error: File not found\n"; 
            return; 
        }
        if ((*f)->snapshot(msg))
            cout << "Snapshot for : " << name << ", saved.\n";
    }
    void showHistory(const string& name) {
        File** f = files.find(name);
        if (!f) 
        { 
            cout << "Error: File not found\n"; 
            return; 
        }
        auto hist = (*f)->getHistory();
        cout << "History for " << name << ":\n";
        if (hist.empty()) cout << "No snapshots.\n";
        else for (auto& h : hist)
            cout << "Version " << h.first << " | "
                 << formatTime(h.second.first) << " | "
                 << h.second.second << "\n";
    }
    void rollbackFile(const string& name, int v = -1) {
        File** f = files.find(name);
        if (!f) 
        { 
            cout << "Error: File not found\n"; 
            return; 
        }
        if ((*f)->rollback(v))
            cout << "Rollback done. Active = " << (*f)->active_version->version_id << "\n";
    }
};
string QuoteFree(const string& str) {
    if (str.size() >= 2 && str.front() == '"' && str.back() == '"') {
        return str.substr(1, str.size() - 2);
    }
    return str;
}
string WhiteFree(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

int main() {
    FileSystem fs;
    string line;

    cout << "Welcome to Time-Travelling File System\n";
    cout << "Enter commands ('STOP' or 'EXIT' to quit):\n";

    while (getline(cin, line)) {
        string command = WhiteFree(line);
        if (command.empty() ||command[0] =='#') continue;

        if (command == "EXIT" || command == "STOP") {
            cout << "Exiting Time-Travelling File System. Bye, and have a nice day ahead.\n";
            break;
        }
        istringstream Stream(command);
        string cmd;
        Stream >> cmd;
        if (cmd =="CREATE") {
            string filename;
            if (Stream >> filename) fs.createFile(filename);
            else cout << "Usage: CREATE <filename>\n";

        }
        else if (cmd =="INSERT"|| cmd =="UPDATE"|| cmd =="SNAPSHOT") {
            string filename; 
            Stream >> filename;
            string rest; getline(Stream, rest);
            string arg = QuoteFree(WhiteFree(rest));

            if (filename.empty() ||arg.empty()) {
                cout << "Usage: " << cmd << " <filename> <content_or_message>\n";
            } else if (cmd == "INSERT") fs.insertToFile(filename, arg);
            else if (cmd == "UPDATE") fs.updateFile(filename, arg);
            else fs.snapshotFile(filename,arg);

        }
        else if (cmd == "READ") {
            string filename;
            if (Stream >> filename) fs.readFile(filename);
            else cout << "Usage: READ <filename>\n";

        }
        else if (cmd == "HISTORY") {
            string filename;
            if (Stream >> filename) fs.showHistory(filename);
            else cout << "Usage: HISTORY <filename>\n";

        }
        else if (cmd == "ROLLBACK") {
            string filename; Stream >> filename;
            if (filename.empty()) {
                cout << "Usage: ROLLBACK <filename> [versionID]\n";
            } else {
                int ver;
                if (Stream >> ver) fs.rollbackFile(filename, ver);
                else fs.rollbackFile(filename);
            }

        }
        else if (cmd == "BIGGEST_TREES") {
            int n = 5; 
            Stream >> n;
            fs.showBiggestTrees(n > 0 ? n : 5);

        }
        else if (cmd == "RECENT_FILES") {
            int n = 5; 
            Stream >> n;
            fs.showRecentFiles(n > 0 ? n : 5);

        }
        else 
        {
            cout << "Unknown command: '" << cmd << "'\n";
        }
    }
    return 0;
}
