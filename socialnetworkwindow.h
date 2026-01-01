#ifndef SOCIALNETWORKWINDOW_H
#define SOCIALNETWORKWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QTableWidget>
#include "network.h"
#include <QFileDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
class SocialNetworkWindow;
}
QT_END_NAMESPACE

class SocialNetworkWindow : public QMainWindow
{
    Q_OBJECT

public:
    SocialNetworkWindow(QWidget *parent = nullptr);
    ~SocialNetworkWindow();

private slots:
    void onLoginClicked();                // Slot for handling login
    void onFriendClicked(int row, int column); // Slot for navigating to a friend's profile
    void onAddFriendClicked();            // Slot for adding a friend
    void onGoBackClicked();               // Slot for navigating back to logged-in user’s profile
    void onSuggestionClicked(int row, int column); // Slot for the friend suggestion table
    void setupLoginUI();                  // Initialize login UI components
    void setupProfileUI();                // Initialize profile UI components
    void displayProfile();                 // Update UI based on currentUser_
    void onChooseImageClicked();

private:
    Ui::SocialNetworkWindow *ui;
    Network network_;                     // Social network instance
    User *loggedInUser_;                  // Pointer to the logged-in user
    User *currentUser_;                   // Pointer to the currently displayed user

};

#endif // SOCIALNETWORKWINDOW_H
