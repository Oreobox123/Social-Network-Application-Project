#ifndef POST_H
#define POST_H
#include <string>
#include <sstream>
#include <fstream>

class Post {
public:

	Post();
	Post(int messageId, int ownerId, std::string message, int likes);

	// Pre: None.
	// Post: Returns a string representing the post details.
	virtual std::string toString() const;

	// Pre: None.
	// Post: Returns the unique ID for the post.
	int getMessageId() const;

	// Pre: None.
	// Post: Returns the unique ID of the post owner.
	int getOwnerId() const;

	// Pre: None.
	// Post: Returns the message content as a string.
	std::string getMessage() const;

	// Pre: None.
	// Post: Returns the like count of the post.
	int getLikes() const;

	// Pre: None.
	// Post: A string representing the author (empty for the base Post class)
	virtual std::string getAuthor() const;

	// Pre: None.
	// Post: A boolean indicating whether the post is public (false for the base Post class).
	virtual bool getIsPublic() const;

	// Pre: `outfile` must be a valid and open ofstream.
	// Post: Outputs the post details to the specified file.
    //virtual function for writing posts
    virtual void writePost(std::ofstream& outfile) const;
	
private:
	
	int messageId_;
	int ownerId_;
	std::string message_;
	int likes_;
	

};


class IncomingPost : public Post {
public:
	IncomingPost();

	IncomingPost(int messageId, int ownerId, std::string message, 
		int likes, bool isPublic, std::string author);

	// Pre: None.
	// Post: Returns a string representing the IncomingPost details.
	std::string toString() const;

	// Pre: None.
	// Post: Returns the author name of the incoming post.
	std::string getAuthor() const;

	// Pre: None.
	// Post: Returns the privacy status of the incoming post.
	bool getIsPublic() const;

	// Pre: `outfile` must be a valid and open ofstream.
	// Post: Outputs the incoming post details to the specified file.
	void writePost(std::ofstream& outfile) const;

private:
	
	std::string author_;
	bool isPublic_;

};
#endif // POST_H
