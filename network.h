#ifndef NETWORK_H
#define NETWORK_H

#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include "user.h"
#include <map>

class Network {

public:
    //constructors
    Network(); // default constructor

    //member functions

    // Pre: id must be a valid user ID
    // Post:Returns a pointer to the User with the given ID
    User* getUser(int id);

    // Pre: user pointer must point to a valid User object
    // Post: Adds the given user to the network
    void addUser(User* user);

    // Pre: s1 and s2 must be valid names in the format "First Last"
    // Post: Adds a friend connection between the two users with the names s1 and s2
    int addConnection(std::string s1, std::string s2);

    // Pre: s1 and s2 must be valid names in the format "First Last"
    // Posts: Deletes a friend connection between two users.
    int deleteConnection(std::string s1, std::string s2);

    // Pre: name must be in the format "First Last"
    // Post: Returns the User's ID
    int getId(std::string name);

    // Pre: None
    // Post: Returns the number of users in the network
    int numUsers() const;

    // File I/O

    // Pre: fname must point to a valid file path
    // Post: Reads the user data from the file and initializes the network
    void readUsers(const char* fname);

    // Pre: fname must point to a valid file path
    // Post: Writes the user data to the file in the specified format
    void writeUsers(const char* fname);

    // New Methods for HW2

    // Pre: 'from' and 'to' are valid user IDs within the network.
    // Post: Returns a vector of user IDs representing the shortest path from 'from' to 'to'.
    std::vector<int> shortestPath(int from, int to);

    // Pre: 'from' is a valid user ID within the network, and 'distance' is a non-negative integer.
    // Post: Finds a user exactly 'distance' edges away from 'from' and sets 'to' to that user's ID.
    std::vector<int> distanceUser(int from, int& to, int distance);

    // Pre: 'who' is a valid user ID within the network.
    // Post: Returns a vector of user IDs representing the best friend suggestions for the user 'who'.
    //       Sets 'score' to the number of mutual friends for the suggestions.
    std::vector<int> suggestFriends(int who, int& score);

    // Pre: The network of users and their relationships is initialized.
    // Post: Returns a vector of vectors, where each inner vector contains the IDs of users in the same connected component (group).
    std::vector<std::vector<int>> groups();

    // Pre: `ownerId` must correspond to a valid user, `message` should not be empty, `likes` should be non-negative,
    //      and `authorName` should be provided if `isIncoming` is true.
    // Post: A new Post (or IncomingPost) is created and added to the user's list of posts, as indicated by `ownerId`.
    void addPost(int ownerId, const std::string& message, int likes, bool isIncoming, const std::string& authorName, bool isPublic);

    // Pre: `ownerId` must refer to a valid user, `howMany` should be non-negative, and `showOnlyPublic` should be true 
    //     if only public posts are requested.
    // Post: Returns a string containing up to `howMany` posts for the specified user, optionally filtered by privacy.
    std::string getPostsString(int ownerId, int howMany, bool showOnlyPublic);

    // Pre: fname must point to a valid file path
    // Post: Reads the post data from the file and initializes the network
    int readPosts(const char* fname);

    // Pre: fname must point to a valid file path
    // Post: Writes the post data to the file in the specified format
    int writePosts(const char* fname);

    //new readwriteimage for HW8
    // Pre: A valid file path filename is provided as input.
    // Post: The file is read, and userImagePaths_ is populated with user IDs and their corresponding image paths.
    void readImagePaths(const std::string& filename);

    // Pre: userId is a valid user ID and imagePath is a valid file path to an image file.
    // Post: Updates userImagePaths_ with the new or updated mapping for userId and imagePath.
    void writeImagePath(int userId, const std::string& imagePath);

    // Pre: userId is a valid user ID. userImagePaths_ contains user ID and image path mappings.
    // Post: Returns the image path associated with userId if found. If userId does not exist in userImagePaths_ returns an empty string.
    std::string getImagePath(int userId) const;
    

private:
    std::vector<User*> users_; // Vector of User pointers
    std::vector<Post*> posts_;
    int nextMessageId_;

    // New private fields for image storage and HW8
    std::string imageFilePath_;                // File path for user_images.txt
    int imageCount_;                           // Number of users with saved images
    std::map<int, std::string> userImagePaths_; // Maps user ID to image path
};

#endif // NETWORK_H
