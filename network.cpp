#include "network.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <set>
#include <algorithm>


Network::Network() : nextMessageId_(0) {}

// Get a user by ID
User* Network::getUser(int id) {
    if (id >= 0 && id < users_.size()) {
        return users_[id];
    }
    return nullptr;
}

// Add user to the network
void Network::addUser(User* user) {
    users_.push_back(user);

}

// Add a friend connection between two users
int Network::addConnection(std::string s1, std::string s2) {
    int id1 = getId(s1);
    int id2 = getId(s2);

    if (id1 == -1 || id2 == -1){
        return -1;
    }

    users_[id1]->addFriend(id2);
    users_[id2]->addFriend(id1);
    return 0;
}

// Remove a friend connection between two users
int Network::deleteConnection(std::string s1, std::string s2) {
    int id1 = getId(s1);
    int id2 = getId(s2);

    if (id1 == -1 || id2 == -1){
        return -1;
    }
    users_[id1]->deleteFriend(id2);
    users_[id2]->deleteFriend(id1);
    return 0;
}

// Get the ID of a User by their name
int Network::getId(std::string name) {
    for (size_t i = 0; i < users_.size(); ++i) {
        if (users_[i]->getName() == name) {
            return users_[i]->getId();
        }

    }
    return -1;

}

// Get the number of users in the network
int Network::numUsers() const {
    return users_.size();

}


//read user data from file
void Network::readUsers(const char* fname) {
    std::string myline;
    std::ifstream myfile(fname);

    getline(myfile, myline);
    std::stringstream ss(myline);
    int num_users = std::stoi(myline);  // first line is number of users

    for (int i = 0; i < num_users; ++i) {
        //read id
        std::getline(myfile, myline);
        int id = std::stoi(myline);

        // Read name
        std::getline(myfile, myline);
        std::string name = myline.substr(1);  // Remove tab

        // Read birth year
        std::getline(myfile, myline);
        int year = std::stoi(myline.substr(1));  // Remove tab

        // Read zip code
        std::getline(myfile, myline);
        int zip = std::stoi(myline.substr(1));  // Remove tab

        // Read friends (space-separated IDs)
        std::getline(myfile, myline);
        std::stringstream ss(myline.substr(1));  // Remove tab
        std::set<int> friends;
        int friend_id;
        while (ss >> friend_id) {
            friends.insert(friend_id);
        }

        // Create the user and add it to the network
        User* user = new User(id, name, year, zip, friends);
        addUser(user);
    }

    myfile.close();
}

// Write user data to a file
void Network::writeUsers(const char* fname) {
    std::ofstream myfile(fname);

    // Write the number of users
    myfile << users_.size() << std::endl;

    // Write each user's data
    for (User* user : users_) {
        myfile << user->getId() << std::endl;
        myfile << "\t" << user->getName() << std::endl;
        myfile << "\t" << user->getYear() << std::endl;
        myfile << "\t" << user->getZip() << std::endl;

        // Write the user's friends (space-separated)
        myfile << "\t";
        const std::set<int>& friends = user->getFriends();
        for (int friend_id : friends) {
            myfile << friend_id << " ";
        }
        myfile << std::endl;
    }

    myfile.close();
}

// Shortest path method to find shortest path between 'from' and 'to'
std::vector<int> Network::shortestPath(int from, int to) {
    // Ensure valid user IDs
    if (from >= users_.size() || to >= users_.size() || from < 0 || to < 0) {
        std::cerr << "Invalid user IDs." << std::endl;
        return {};
    }

    // BFS setup
    std::queue<int> q;
    std::vector<bool> visited(users_.size(), false);
    std::vector<int> prev(users_.size(), -1);  // Store the previous node to reconstruct the path
    visited[from] = true;
    q.push(from);

    // BFS
    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        // Check all friends of the current user
        for (int neighbor : users_[cur]->getFriends()) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                prev[neighbor] = cur;
                q.push(neighbor);

                // If to is reached, stop early
                if (neighbor == to) {
                    break;
                }
            }
        }
    }

    // If the destination wasn't reached returns an empty vector
    if (!visited[to]) {
        std::cerr << "No path found between users." << std::endl;
        return {};
    }

    // Reconstruct the path from `to` to `from` using `prev`
    std::vector<int> path;
    for (int at = to; at != -1; at = prev[at]) {
        path.push_back(at);
    }

    // Reversing the path
    std::reverse(path.begin(), path.end());

    return path;
}

// distance user method
std::vector<int> Network::distanceUser(int from, int& to, int distance) {
    // Check if the 'from' index is valid
    if (from < 0 || from >= users_.size()) {
        to = -1;
        return {};
    }

    // BFS setup
    std::queue<int> q;
    std::vector<bool> visited(users_.size(), false);
    std::vector<int> prev(users_.size(), -1);
    std::vector<int> dist(users_.size(), -1);

    visited[from] = true;
    dist[from] = 0;
    q.push(from);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        // Iterate over the current user's friends
        for (auto neighbor : users_[cur]->getFriends()) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                prev[neighbor] = cur;
                dist[neighbor] = dist[cur] + 1;

                // Check distance match
                if (dist[neighbor] == distance) {
                    to = neighbor;

                    // Build the path
                    std::vector<int> path;
                    int temp = neighbor;
                    while (temp != from) {
                        path.insert(path.begin(), temp);  // Insert at the beginning
                        temp = prev[temp];
                    }
                    path.insert(path.begin(), from);  // Add the starting user
                    return path;
                }

                q.push(neighbor);
            }
        }
    }

    // If no user was found at the given distance
    to = -1;
    return {};
}

//Suggest friends method
std::vector<int> Network::suggestFriends(int who, int& score) {
    User* targetUser = getUser(who);
    if (!targetUser) {
        // If the user doesn't exist, return empty vector and score 0
        score = 0;
        return {};
    }

    const std::set<int>& currentFriends = targetUser->getFriends();
    std::vector<int> friendScores(users_.size(), 0);  // Array to store the score for each user by ID
    score = 0;

    // Go through the user's friends
    for (int friendId : currentFriends) {
        User* friendUser = getUser(friendId);
        if (!friendUser) continue;

        // Go through each friend's friends
        const std::set<int>& friendsOfFriend = friendUser->getFriends();
        for (int potentialFriendId : friendsOfFriend) {
            // Ignore if this is the original user or someone who is already a friend
            if (potentialFriendId == who || currentFriends.count(potentialFriendId) > 0) {
                continue;
            }

            // Increment the score for potential friend
            friendScores[potentialFriendId]++;

            // Update the highest score found
            if (friendScores[potentialFriendId] > score) {
                score = friendScores[potentialFriendId];
            }
        }
    }

    // Find all users who have the highest score
    std::vector<int> suggestedFriends;
    for (int i = 0; i < friendScores.size(); ++i) {
        if (friendScores[i] == score && score > 0) {
            suggestedFriends.push_back(i);
        }
    }

    return suggestedFriends;
}


// Groups method
std::vector<std::vector<int>> Network::groups() {
    std::vector<bool> visited(users_.size(), false); // Tracking visited users
    std::vector<std::vector<int>> connectedComponents; // To store the groups

    // Helper function for DFS
    auto DFS = [&](int source) {
        std::stack<int> stck;
        std::vector<int> component;
        stck.push(source);
        visited[source] = true;

        while (!stck.empty()) {
            int cur = stck.top(); // Get the current user
            stck.pop(); // Remove the current user from the stack
            component.push_back(cur); // Add the current user to the component

            // Explore all friends (neighbors)
            const std::set<int>& friends = users_[cur]->getFriends();
            for (int neighbor : friends) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    stck.push(neighbor);
                }
            }
        }

        return component;
    };

    // Main loop to find all components
    for (int i = 0; i < users_.size(); ++i) {
        if (!visited[i]) {
            std::vector<int> component = DFS(i);
            connectedComponents.push_back(component);
        }
    }

    // Output the connected components with brackets
    std::cout << "Connected Components:\n";
    for (const auto& group : connectedComponents) {
        std::cout << "[ ";
        for (int user : group) {
            std::cout << user << " ";
        }
        std::cout << "]\n";
    }

    return connectedComponents; // Return all connected components
}

//Add post
void Network::addPost(int ownerId, const std::string& message, int likes, bool isIncoming, const std::string& author, bool isPublic) {
    // Check if the owner exists
    if (ownerId >= users_.size()) {
        std::cerr << "Invalid ownerId: " << ownerId << std::endl;
        return;  // Exit the function if the ownerId is invalid
    }

    Post* newPost;

    if (isIncoming) {
        // Create an IncomingPost with a unique messageId for the entire network
        newPost = new IncomingPost(nextMessageId_, ownerId, message, likes, isPublic, author);
    } else {
        // Create a regular Post with a unique messageId for the entire network
        newPost = new Post(nextMessageId_, ownerId, message, likes);
    }

    // Increment the messageId counter for the network
    nextMessageId_++;

    // Add the post to the owner's post list
    users_[ownerId]->addPost(newPost);

    // Add the post to the network-wide list of posts
    posts_.push_back(newPost);
}

std::string Network::getPostsString(int ownerId, int howMany, bool showOnlyPublic){
    // Find the user by ownerId
    User* user = getUser(ownerId);

    if (user == nullptr) {
        // If user is not found, handle the error
        std::cerr << "User with ID " << ownerId << " not found." << std::endl;
        return "";
    }

    // Call the getPostsString method
    return user->getPostsString(howMany, showOnlyPublic);

}

// Helper function to compare posts by messageId
bool comparePostsById(const Post* a, const Post* b) {
    return a->getMessageId() < b->getMessageId();
}

int Network::readPosts(const char* fname) {
    std::ifstream infile(fname);
    if (!infile.is_open()) {
        return -1;  // Return -1 if the file cannot be opened
    }

    int numPosts;
    infile >> numPosts;  // Read the number of posts
    infile.ignore();     // Ignore the newline after the number

    for (int i = 0; i < numPosts; ++i) {
        int messageId, ownerId, likes;
        std::string message, privacyStatus, author;

        infile >> messageId;
        infile.ignore();  // Ignore newline

        std::getline(infile, message);
        if (!message.empty() && message[0] == '\t') {
            message = message.substr(1);  // Remove the leading tab
        }

        infile >> ownerId;
        infile.ignore();  // Ignore newline

        infile >> likes;
        infile.ignore();  // Ignore newline

        std::getline(infile, privacyStatus);

        if (privacyStatus == "\tpublic" || privacyStatus == "\tprivate") {
            std::getline(infile, author);
            if (!author.empty() && author[0] == '\t') {
                author = author.substr(1);  // Remove the leading tab
            }

            Post* newPost = new IncomingPost(messageId, ownerId, message, likes, privacyStatus == "\tpublic", author);
            getUser(ownerId)->addPost(newPost);
            posts_.push_back(newPost);
        } else {
            Post* newPost = new Post(messageId, ownerId, message, likes);
            getUser(ownerId)->addPost(newPost);
            posts_.push_back(newPost);
        }

        // Update nextMessageId_ to the highest current messageId + 1
        if (messageId >= nextMessageId_) {
            nextMessageId_ = messageId + 1;
        }
    }

    infile.close();
    return 0;
}
// Write posts
int Network::writePosts(const char* fname) {
    std::ofstream outfile(fname);
    if (!outfile.is_open()) {
        return -1;
    }

    // Sort posts by messageId
    std::sort(posts_.begin(), posts_.end(), comparePostsById);

    // Write number of posts to the file
    outfile << posts_.size() << "\n";

    // Write each post using polymorphism
    for (const Post* post : posts_) {
        post->writePost(outfile);  // Call the virtual function
    }

    outfile.close();
    return 0;
}

void Network::readImagePaths(const std::string& filename) {
    imageFilePath_ = filename;
    std::ifstream infile(filename);

    if (!infile) return;

    std::string line;

    // Read number of users with images
    if (std::getline(infile, line)) {
        imageCount_ = std::stoi(line);
    }

    // Read each user's ID and image path
    while (std::getline(infile, line)) {
        std::istringstream iss(line);
        int userId;
        std::string imagePath;

        if (line.empty()) continue; // Skip empty lines

        if (line[0] == '\t') { // Lines starting with a tab indicate user data
            // Parse user ID
            line.erase(0, 1); // Remove the leading tab
            std::istringstream userIdStream(line);
            userIdStream >> userId;

            // Read the next line for the image path
            if (std::getline(infile, imagePath)) {
                if (!imagePath.empty() && imagePath[0] == '\t') {
                    imagePath.erase(0, 1); // Remove the leading tab
                    userImagePaths_[userId] = imagePath;
                }
            }
        }
    }
}

void Network::writeImagePath(int userId, const std::string& imagePath) {
    userImagePaths_[userId] = imagePath;

    // Write updated map to the file
    std::ofstream outfile(imageFilePath_);
    if (!outfile) return;

    // Write the count
    outfile << userImagePaths_.size() << "\n";

    // Write each user's ID and image path in the specified format
    for (const auto& entry : userImagePaths_) {
        outfile << "\t" << entry.first << "\n";     // User ID line
        outfile << "\t" << entry.second << "\n";   // Image path line
    }
}

std::string Network::getImagePath(int userId) const {
    auto it = userImagePaths_.find(userId);
    if (it != userImagePaths_.end()) {
        return it->second; // Return the image path if found
    }
    return ""; // Return an empty string if no image path is found
}
