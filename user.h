#ifndef USER_H
#define USER_H

#include <set>
#include <string>
#include <vector>
#include "post.h"

class User {
public:
    // Constructors
    User();  // Default constructor
    User(int id, std::string name, int year, int zip, std::set<int> friends);  // Parameterized constructor

    // Accessor methods (Getters)

    // Pre: None
    // Post: returns user's ID
    int getId() const;

    // Pre: None
    // Post: returns the user's full name
    std::string getName() const;

    // Pre: None
    // Post: Returns the user's birth year
    int getYear() const;

    // Pre: None
    // Post: Returns the user's zip code
    int getZip() const;

    // Pre: None
    // Post: Returns a reference to the set of friend IDs
    std::set<int>& getFriends();

    // Mutator methods

    // Pre: id must be a valid user id
    // Post: The friend with the given ID is added to the user's friend set.
    void addFriend(int id);      // Add a friend by their id

    // Pre: id must be a valid user id
    // Post: The friend with the given ID is removed from the user's friend set.
    void deleteFriend(int id);   // Delete a friend by their id

    // Pre The input Post pointer should point to a valid Post object.
    // Post The user's list of posts is updated to include the new Post.
    void addPost(Post*);

    // Pre: None.
    // Post: The function returns a vector containing pointers to all the user's posts.
    std::vector<Post*> getPosts() const;

    // Pre: `howMany` should be non-negative; showOnlyPublic determines whether to filter only public posts.
    // Post: A string with up to howMany posts is returned, formatted and filtered by privacy.
    std::string getPostsString(int howMany, bool showOnlyPublic) const;

private:
    // Member variables
    int id_;
    std::string name_;
    int year_;
    int zip_;
    std::set<int> friends_;  // Set of friends' ids
    std::vector<Post*> messages_;
};

#endif // USER_H