// Mitchell Sharkus
// CS 300 - Project Two
// ABCU Advising Assistance Program

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Define the course structure
struct Course {
	string courseNumber;
	string courseName;
	vector<string> prerequisites;
};

// Define the binary search tree
class BinarySearchTree {

private:

	// Define the nodes of the tree
	struct Node {
		Course course;
		Node* left;
		Node* right;

		// Initialize the node
		Node(Course newCourse) {
			course = newCourse;
			left = nullptr;
			right = nullptr;
		}
	};

	// Define the root of the tree
	Node* root;

	// Private functions
	void inOrder(Node* node);
	void clear(Node* node);

public:

	// Constructor and destructor
	BinarySearchTree();
	~BinarySearchTree();

	// Public functions
	void Insert(Course course);
	Course* Search(string courseNumber);
	void InOrder();
	void Clear();
};

// Additional functions
string trim(string value);
bool loadCourses(string fileName, BinarySearchTree& courses);
void printCourse(BinarySearchTree& courses, string courseNumber);

/**
 * Main program
 */
int main() {

	BinarySearchTree courses;

	bool isLoaded = false;
	int choice = 0;
	string fileName;
	string courseNumber;

	cout << "Welcome to the course planner." << endl;

	// Keep showing the menu until the user exits
	while (choice != 9) {

		cout << endl;
		cout << "1. Load Data Structure." << endl;
		cout << "2. Print Course List." << endl;
		cout << "3. Print Course." << endl;
		cout << "9. Exit" << endl;
		cout << endl;

		cout << "What would you like to do? ";

		// Read the entire menu input
		string input;

		if (!getline(cin, input)) {
			break;
		}

		// Check that the input contains only a menu number
		stringstream ss(input);
		char extra;

		if (!(ss >> choice) || (ss >> extra)) {
			cout << "Invalid menu option." << endl;
			choice = 0;
			continue;
		}

		switch (choice) {

		case 1:

			// Ask the user for the file name
			cout << "Enter the course file name: ";
			getline(cin, fileName);

			// Load the course information
			isLoaded = loadCourses(trim(fileName), courses);

			if (isLoaded) {
				cout << "Courses loaded successfully" << endl;
			}
			else {
				cout << "Unable to load course information" << endl;
			}

			break;

		case 2:

			// Check if courses have been loaded
			if (!isLoaded) {
				cout << "Please load the courses first" << endl;
			}
			else {
				cout << "Here is a sample schedule:" << endl;
				cout << endl;

				// Print the sorted course list
				courses.InOrder();
			}

			break;

		case 3:

			// Check if courses have been loaded
			if (!isLoaded) {
				cout << "Please load the courses first" << endl;
			}
			else {
				cout << "What course do you want to know about? ";
				getline(cin, courseNumber);

				// Print the requested course
				printCourse(courses, courseNumber);
			}

			break;

		case 9:

			// Exit the program
			cout << "Thank you for using the course planner!" << endl;

			break;

		default:

			// Handle invalid menu options
			cout << choice << " is not a valid option." << endl;

			break;
		}
	}

	return 0;
}

/**
 * Default constructor
 */
BinarySearchTree::BinarySearchTree() {
	// Initialize the root
	root = nullptr;
}

/**
 * Destructor
 */
BinarySearchTree::~BinarySearchTree() {
	// Clear the tree
	Clear();
}

/**
 * Clear all nodes from the tree
 */
void BinarySearchTree::Clear() {
	clear(root);
	root = nullptr;
}

/**
 * Recursively delete nodes from the tree
 */
void BinarySearchTree::clear(Node* node) {
	// Check if the node exists
	if (node != nullptr) {

		// Clear the left side
		clear(node->left);

		// Clear the right side
		clear(node->right);

		// Delete the current node
		delete node;
	}
}

/**
 * Insert a course into the binary search tree
 */
void BinarySearchTree::Insert(Course course) {

	// Check if the tree is empty
	if (root == nullptr) {
		root = new Node(course);
		return;
	}

	// Start at the root
	Node* current = root;

	while (current != nullptr) {

		// If the course number is smaller, go left
		if (course.courseNumber < current->course.courseNumber) {

			// Check if the left node is empty
			if (current->left == nullptr) {
				current->left = new Node(course);
				return;
			}

			// Move to the left node
			current = current->left;
		}

		// If the course number is larger, go right
		else if (course.courseNumber > current->course.courseNumber) {

			// Check if the right node is empty
			if (current->right == nullptr) {
				current->right = new Node(course);
				return;
			}

			// Move to the right node
			current = current->right;
		}

		// Otherwise, the course already exists
		else {
			cout << "Error: Duplicate course number" << endl;
			return;
		}
	}
}

/**
 * Search for a course in the binary search tree
 */

Course* BinarySearchTree::Search(string courseNumber) {

	// Start at the root
	Node* current = root;

	while (current != nullptr) {

		// Check if the course number matches
		if (current->course.courseNumber == courseNumber) {
			return &current->course;
		}

		// If the course number is smaller, go left
		else if (courseNumber < current->course.courseNumber) {
			current = current->left;
		}

		// Otherwise, go right
		else {
			current = current->right;
		}
	}

	// Return nullptr if the course was not found
	return nullptr;
}

/**
 * Print all courses in alphanumeric order
 */
void BinarySearchTree::InOrder() {

	// Start at the root of the tree
	inOrder(root);
}

/**
 * Print the tree using an in-order traversal
 */
void BinarySearchTree::inOrder(Node* node) {

	// Check if the node exists
	if (node != nullptr) {

		// Go through the left side first
		inOrder(node->left);

		// Print the current course
		cout << node->course.courseNumber << ", "
			<< node->course.courseName << endl;

		// Go through the right side
		inOrder(node->right);
	}
}

/**
 * Remove extra whitespace from a string
 */
string trim(string value) {

	// Find the first and last characters that are not whitespace
	size_t first = value.find_first_not_of(" \t\r\n");
	size_t last = value.find_last_not_of(" \t\r\n");

	// Check if the string is empty
	if (first == string::npos) {
		return "";
	}

	// Return the string without extra whitespace
	return value.substr(first, last - first + 1);
}

/**
* Load course information from a file
* and store it in the binary search tree
*/
bool loadCourses(string fileName, BinarySearchTree& courses) {

	// Open the file
	ifstream file(fileName);

	// Clear any previously loaded courses
	courses.Clear();

	// Check if the file was opened
	if (!file.is_open()) {
		cout << "Error: File could not be opened" << endl;
		return false;
	}

	string line;
	string field;

	// Store courses for prerequisite validation
	vector<Course> courseList;

	// Read the file one line at a time
	while (getline(file, line)) {

		stringstream ss(line);
		vector<string> fields;

		// Separate the information by commas
		while (getline(ss, field, ',')) {
			fields.push_back(trim(field));
		}

		// Check for missing course information
		if (fields.size() < 2) {
			cout << "Error: Invalid course format" << endl;
			courses.Clear();
			return false;
		}

		if (fields[0].empty() || fields[1].empty()) {
			cout << "Error: Missing course information" << endl;
			courses.Clear();
			return false;
		}

		// Create a new course
		Course newCourse;
		newCourse.courseNumber = fields[0];
		newCourse.courseName = fields[1];

		// Add any prerequisites to the course
		for (size_t i = 2; i < fields.size(); i++) {

			// Ignore empty prerequisite fields
			if (!fields[i].empty()) {
				newCourse.prerequisites.push_back(fields[i]);
			}
		}


		// Check for duplicate course numbers
		if (courses.Search(newCourse.courseNumber) != nullptr) {
			cout << "Error: Duplicate course number" << endl;
			courses.Clear();
			return false;
		}

		// Insert the course into the tree
		courses.Insert(newCourse);

		// Save the course for prerequisite validation
		courseList.push_back(newCourse);
	}

	// Check for file reading errors
	if (file.bad()) {
		cout << "Error: Unable to read file" << endl;
		courses.Clear();
		return false;
	}

	// Close the file
	file.close();

	// Check if any courses were loaded
	if (courseList.empty()) {
		cout << "Error: No courses found in file" << endl;
		return false;
	}

	// Validate prerequisites after all courses are loaded
	for (Course course : courseList) {

		for (string prerequisite : course.prerequisites) {

			if (courses.Search(prerequisite) == nullptr) {
				cout << "Error: Prerequisite not found: "
					<< prerequisite << endl;

				courses.Clear();
				return false;
			}
		}
	}

	return true;
}

/**
* Search for a course and print its information
*/
void printCourse(BinarySearchTree& courses, string courseNumber) {

	// Remove extra whitespace
	courseNumber = trim(courseNumber);

	// Convert the course number to uppercase
	for (char& character : courseNumber) {
		character = toupper(static_cast<unsigned char>(character));
	}

	// Search for the course
	Course* course = courses.Search(courseNumber);

	// Check if the course was found
	if (course == nullptr) {
		cout << "Course not found" << endl;
		return;
	}

	// Print the course information
	cout << course->courseNumber << ", "
		<< course->courseName << endl;

	// Check if the course has prerequisites
	if (course->prerequisites.empty()) {
		cout << "Prerequisites: None" << endl;
	}
	else {
		cout << "Prerequisites:" << endl;

		// Search for each prerequisite
		for (string prerequisite : course->prerequisites) {

			Course* prereqCourse = courses.Search(prerequisite);

			// Print the prerequisite number and name
			if (prereqCourse != nullptr) {
				cout << prereqCourse->courseNumber << ", "
					<< prereqCourse->courseName << endl;
			}
		}
	}
}