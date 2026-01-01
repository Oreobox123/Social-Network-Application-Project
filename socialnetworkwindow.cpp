#include "socialnetworkwindow.h"
#include "ui_socialnetworkwindow.h"
#include <QMessageBox>
#include <QDebug>
#include <QFileDialog>

SocialNetworkWindow::SocialNetworkWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::SocialNetworkWindow), loggedInUser_(nullptr), currentUser_(nullptr)
{
    ui->setupUi(this);
    ui->imageLabel->hide();
    ui->chooseImage->hide();
    network_.readUsers("users.txt");
    network_.readPosts("posts.txt");
    network_.readImagePaths("user_images.txt");

    setupLoginUI();
    setupProfileUI();

    // Connecting buttons to their respective slots
    connect(ui->loginButton, &QPushButton::clicked, this, &SocialNetworkWindow::onLoginClicked);
    connect(ui->addFriendButton, &QPushButton::clicked, this, &SocialNetworkWindow::onAddFriendClicked);
    connect(ui->goBackButton, &QPushButton::clicked, this, &SocialNetworkWindow::onGoBackClicked);
    connect(ui->friendsTable, &QTableWidget::cellClicked, this, &SocialNetworkWindow::onFriendClicked);
    connect(ui->friendSuggestionsTable, &QTableWidget::cellClicked, this, &SocialNetworkWindow::onSuggestionClicked);
    connect(ui->chooseImage, &QPushButton::clicked, this, &SocialNetworkWindow::onChooseImageClicked);


    // Initially, show only login UI
    ui->profileTitleLabel->hide();
    ui->friendsTable->hide();
    ui->recentPostsLabel->hide();
    ui->friendSuggestionsTable->hide();
    ui->addFriendButton->hide();
    ui->goBackButton->hide();
    ui->loginPromptLabel->show();
    ui->loginTextEdit->show();
    ui->loginButton->show();
}

SocialNetworkWindow::~SocialNetworkWindow()
{
    delete ui;
}

void SocialNetworkWindow::setupLoginUI()
{
    ui->loginPromptLabel->setText("Enter your name:");
    ui->loginTextEdit->clear();
}

void SocialNetworkWindow::setupProfileUI()
{
    ui->profileTitleLabel->clear();
    ui->friendsTable->setColumnCount(1);
    ui->friendsTable->setHorizontalHeaderLabels(QStringList() << "Friends");
    ui->recentPostsLabel->clear();
    ui->friendSuggestionsTable->setColumnCount(1);
    ui->friendSuggestionsTable->setHorizontalHeaderLabels(QStringList() << "Suggested Friends");

    // Hide profile UI components initially
    ui->profileTitleLabel->hide();
    ui->friendsTable->hide();
    ui->recentPostsLabel->hide();
    ui->friendSuggestionsTable->hide();
}

void SocialNetworkWindow::onLoginClicked()
{
    QString name = ui->loginTextEdit->toPlainText().trimmed(); // remove any leading/trailing whitespace

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Invalid Input", "Please enter a name.");
        return;
    }

    // Look up the ID without adding a tab character
    int userId = network_.getId(name.toStdString());
    if (userId == -1) {
        QMessageBox::warning(this, "Login Failed", "User not found. Try again.");
        ui->loginTextEdit->clear();
        return;
    }

    loggedInUser_ = network_.getUser(userId);
    currentUser_ = loggedInUser_;
    displayProfile();
}

void SocialNetworkWindow::displayProfile()
{
    // Hide login UI components
    ui->loginPromptLabel->hide();
    ui->loginTextEdit->hide();
    ui->loginButton->hide();

    // Show profile UI components
    ui->profileTitleLabel->show();
    ui->friendsTable->show();
    ui->recentPostsLabel->show();

    if (currentUser_ == loggedInUser_) {
        ui->friendSuggestionsTable->show();
        ui->chooseImage->show();  // Show chooseImage button for the user's own profile
        ui->imageLabel->show();   // Show imageLabel for the user's own profile
    } else {
        ui->friendSuggestionsTable->hide();
        ui->chooseImage->hide();  // Hide chooseImage button for other profiles
    }

    if (currentUser_ == loggedInUser_) {
        ui->friendSuggestionsTable->show();
        ui->chooseImage->show();  // Show chooseImage button for the user's own profile
        ui->imageLabel->show();   // Show imageLabel for the user's own profile
    } else {
        ui->friendSuggestionsTable->hide(); // Hide if not viewing own profile
    }

    ui->profileTitleLabel->setText(currentUser_ == loggedInUser_ ? "My Profile" : QString::fromStdString(currentUser_->getName()) + "'s Profile");

    // Update friends list
    const auto &friends = currentUser_->getFriends();
    ui->friendsTable->setRowCount(static_cast<int>(friends.size()));
    int row = 0;
    for (int friendId : friends) {
        User *friendUser = network_.getUser(friendId);
        QTableWidgetItem *item = new QTableWidgetItem(QString::fromStdString(friendUser->getName()));
        ui->friendsTable->setItem(row++, 0, item);
    }

    // Update recent posts
    if (currentUser_ == loggedInUser_){
        ui->recentPostsLabel->setText(QString::fromStdString(loggedInUser_->getPostsString(5, false)));
    } else{
        ui->recentPostsLabel->setText(QString::fromStdString(currentUser_->getPostsString(5, true)));
    }

    // Friend suggestions
    if (currentUser_ == loggedInUser_) {
        int suggestionScore = 0;
        auto suggestedFriends = network_.suggestFriends(loggedInUser_->getId(), suggestionScore);
        ui->friendSuggestionsTable->setRowCount(static_cast<int>(suggestedFriends.size()));

        row = 0;
        for (int suggestionId : suggestedFriends) {
            User *suggestedUser = network_.getUser(suggestionId);
            QTableWidgetItem *item = new QTableWidgetItem(QString::fromStdString(suggestedUser->getName()));
            ui->friendSuggestionsTable->setItem(row++, 0, item);
        }
    }

    ui->addFriendButton->setVisible(currentUser_ != loggedInUser_);
    ui->goBackButton->setVisible(currentUser_ != loggedInUser_);

    ui->addFriendButton->setVisible(currentUser_ != loggedInUser_);
    ui->goBackButton->setVisible(currentUser_ != loggedInUser_);

    // Display profile image if available
    int userId = currentUser_->getId();
    std::string imagePath = network_.getImagePath(userId);

    if (!imagePath.empty()) {
        // Load and scale the profile image
        QImage image(QString::fromStdString(imagePath));
        if (!image.isNull()) {
            image = image.scaledToWidth(ui->imageLabel->width(), Qt::SmoothTransformation);
            ui->imageLabel->setPixmap(QPixmap::fromImage(image));
        }
    } else {
        // Clear the image label if no image exists for the user
        ui->imageLabel->clear();
    }
}

void SocialNetworkWindow::onFriendClicked(int row, int column)
{
    QTableWidgetItem *item = ui->friendsTable->item(row, column);
    QString friendName = item->text();
    int friendId = network_.getId(friendName.toStdString());

    if (friendId != -1) {
        currentUser_ = network_.getUser(friendId);
        displayProfile();
    }
}

void SocialNetworkWindow::onAddFriendClicked()
{
    if (currentUser_ == nullptr || loggedInUser_ == nullptr) return;

    loggedInUser_->addFriend(currentUser_->getId());
    currentUser_->addFriend(loggedInUser_->getId());

    network_.writeUsers("users.txt");
    displayProfile();
}

void SocialNetworkWindow::onSuggestionClicked(int row, int column)
{
    QTableWidgetItem *item = ui->friendSuggestionsTable->item(row, column);
    QString suggestedFriendName = item->text();
    int suggestedFriendId = network_.getId(suggestedFriendName.toStdString());
    if (suggestedFriendId != -1) {

        currentUser_ = network_.getUser(suggestedFriendId); // Store the selected friend temporarily
        // Show the "Add Friend" button
        ui->addFriendButton->setVisible(true);
    }
}

void SocialNetworkWindow::onGoBackClicked()
{
    currentUser_ = loggedInUser_;
    displayProfile();
}

void SocialNetworkWindow::onChooseImageClicked()
{
    // Open file dialog for the user to select an image
    QString filename = QFileDialog::getOpenFileName(this, tr("Choose"), "/Users/meyus/Desktop/Imagefile", tr("Images (*.png *.jpg *.jpeg *.bmp *.gif)"));

    if (QString::compare(filename, QString()) != 0) {
        QImage image;
        bool valid = image.load(filename);

        if (valid) {
            // Scale the image and set it to the label
            image = image.scaledToWidth(ui->imageLabel->width(), Qt::SmoothTransformation);
            ui->imageLabel->setPixmap(QPixmap::fromImage(image));

            // Save the image path to persist it between sessions
            int userId = loggedInUser_->getId(); // Assuming loggedInUser_ is the current logged-in user
            network_.writeImagePath(userId, filename.toStdString());
        } else {
            // Handle invalid image
            QMessageBox::warning(this, tr("Invalid Image"), tr("The selected file could not be loaded as an image. Please choose a valid image file."));
        }
    }
}
