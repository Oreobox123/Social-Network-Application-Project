#include "post.h"
#include <string>
#include <sstream>
#include <fstream>
	
	//Post class 
	Post::Post() : messageId_(0), ownerId_(0), message_(""), likes_(0) {}
	Post::Post(int messageId, int ownerId, std::string message, int likes)
		: messageId_(messageId), ownerId_(ownerId), message_(message), likes_(likes) {}
	
	std::string Post::toString() const{
		//return message_ + "Liked by" + /*could be getLikes*/std::to_string(likes_) + " people.";
		return message_ + " Liked by " + std::to_string(likes_) + " people.";
	}

	//Getters
	int Post::getMessageId() const{
		return messageId_;
	}

	int Post::getOwnerId() const{
		return ownerId_;
	}

	std::string Post::getMessage() const{
		return message_;
	}

	int Post::getLikes() const{
		return likes_;
	}

	std::string Post::getAuthor() const{
		return "";
	}

	bool Post::getIsPublic() const{
		return true;
	}

	//WritePost for the Post
	void Post::writePost(std::ofstream& outfile) const {
	    outfile << getMessageId() << "\n";
	    outfile << "\t" << getMessage() << "\n";
	    outfile << "\t" << getOwnerId() << "\n";
	    outfile << "\t" << getLikes() << "\n";
	    outfile << "\n\n"; // Two empty lines for a regular Post
	}



	//IncomingPost class
	IncomingPost::IncomingPost() : Post(), isPublic_(true), author_("") {}

	IncomingPost::IncomingPost(int messageId, int ownerId, std::string message, int likes, bool isPublic, std::string author)
	    : Post(messageId, ownerId, message, likes), isPublic_(isPublic), author_(author) {}

	std::string IncomingPost::getAuthor() const {
	    return author_;
	}

	bool IncomingPost::getIsPublic() const {
	    return isPublic_;
	}
	
	//WritePost for incoming post
	void IncomingPost::writePost(std::ofstream& outfile) const {
	    outfile << getMessageId() << "\n";
	    outfile << "\t" << getMessage() << "\n";
	    outfile << "\t" << getOwnerId() << "\n";
	    outfile << "\t" << getLikes() << "\n";
	    outfile << "\t" << (getIsPublic() ? "public" : "private") << "\n";
	    outfile << "\t" << getAuthor() << "\n";
	}

	std::string IncomingPost::toString() const {
	    // Call the Post's toString method for the message part
	    std::string postString = Post::toString();
	    
	    // Add "(private)" if the post is not public
	    std::string privacy = isPublic_ ? "" : " (private)";
	    
	    // Return the formatted string with the author and privacy
	    return author_ + " wrote" + privacy + ": " + postString;
	}