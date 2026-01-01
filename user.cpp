#include "user.h"
#include <sstream>

// Constructors
User::User() : id_(0), name_(""), year_(0), zip_(0), friends_() {}

// Parameterized constructor
User::User(int id, std::string name, int year, int zip, std::set<int> friends)
    : id_(id), name_(name), year_(year), zip_(zip), friends_(friends) {}

// Accessor methods (Getters)
int User::getId() const {
    return id_;
}

std::string User::getName() const {
    return name_;
}

int User::getYear() const {
    return year_;
}

int User::getZip() const {
    return zip_;
}

std::set<int>& User::getFriends() {
    return friends_;
}

// Mutator methods
void User::addFriend(int id) {
    friends_.insert(id);
}

void User::deleteFriend(int id) {
    friends_.erase(id);
}

void User::addPost(Post* post) {
    messages_.push_back(post);  // Add the Post* to the vector
}

std::vector<Post*> User::getPosts() const {
    return messages_;
}

std::string User::getPostsString(int howMany, bool showOnlyPublic) const {
    std::ostringstream output;
    int count = 0;
    int totalPosts = messages_.size();

    for (int i = totalPosts - 1; i >= 0 && count < howMany; --i) {
        Post* currentPost = messages_[i];


        //check showonlypublic flag
        if (!showOnlyPublic || currentPost->getIsPublic()) {
            if (count > 0) {
                output << "\n\n";
            }
        output << currentPost->toString();
        count++;
        }
    }

    return output.str();
}

