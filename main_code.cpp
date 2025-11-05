#include <bits/stdc++.h>
using namespace std;

class SocialMedia {
private:
    unordered_map<int, string> users;                    //Hash Map
    unordered_map<int, unordered_set<int>> connections;  // Graph
    unordered_map<int, int> followersCount;

public:
    void addUser(int id, string name) {
        users[id] = name;
        followersCount[id] = 0;
        cout << "User added: " << name << "\n";
    }
    void followUser(int followerID, int followeeID) {
        if (users.find(followerID) == users.end() || users.find(followeeID) == users.end()) {
            cout << "Invalid user IDs!\n";
            return;
        }
        if (followerID == followeeID || connections[followerID].count(followeeID)) {
            cout << "Invalid follow attempt!\n";
            return;
        }

        connections[followerID].insert(followeeID);
        followersCount[followeeID]++;
        cout << users[followerID] << " now follows " << users[followeeID] << "\n";
    }
    void unfollowUser(int followerID, int followeeID) {
        if (connections[followerID].erase(followeeID)) {
            followersCount[followeeID]--;
            cout << users[followerID] << " unfollowed " << users[followeeID] << "\n";
        } else {
            cout << "No existing follow found.\n";
        }
    }

    void showConnections(int userID) {
        if (users.find(userID) == users.end()) {
            cout << "User not found!\n";
            return;
        }

        cout << "\nConnections for " << users[userID] << ": ";
        if (connections[userID].empty()) {
            cout << "No connections.\n";
            return;
        }

        for (auto id : connections[userID]) {
            cout << users[id] << " ";
        }
        cout << "\n";
    }

    //BFS
    void suggestFriends(int userID) {
        if (users.find(userID) == users.end()) {
            cout << "User not found!\n";
            return;
        }

        unordered_set<int> visited;
        queue<int> q;
        q.push(userID);
        visited.insert(userID);

        cout << "\nFriend suggestions for " << users[userID] << ": ";

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            for (int f : connections[curr]) {
                if (!visited.count(f)) {
                    visited.insert(f);
                    if (f != userID && !connections[userID].count(f))
                        cout << users[f] << " ";
                    q.push(f);
                }
            }
        }
        cout << "\n";
    }

    //Linear Search
    void mostFollowedUser() {
        if (users.empty()) {
            cout << "No users available.\n";
            return;
        }

        int maxFollowers = -1;
        string topUser = "";
        for (auto &u : followersCount) {
            if (u.second > maxFollowers) {
                maxFollowers = u.second;
                topUser = users[u.first];
            }
        }

        cout << "\nMost Followed User: " << topUser 
             << " (" << maxFollowers << " followers)\n";
    }
};
int main() {
    SocialMedia sm;

    sm.addUser(1, "Rishit");
    sm.addUser(2, "Prashant");
    sm.addUser(3, "Virat");
    sm.addUser(4, "Rohit");

    sm.followUser(1, 2);
    sm.followUser(2, 3);
    sm.followUser(3, 4);
    sm.followUser(4, 1);
    sm.followUser(1, 3);

    sm.showConnections(1);
    sm.suggestFriends(2);

    sm.unfollowUser(1, 3);

    sm.mostFollowedUser();

    return 0;
}
