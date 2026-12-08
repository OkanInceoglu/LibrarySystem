#include <iostream>
#include <string>
#include <vector>
#include <map>

class Book {
private:
	std::string title;
	std::string author;
	int year;
	std::string genre;
	int pages;
public:
	Book() {
		title = "";
		author = "";
		year = 0;
		genre = "";
		pages = 0;
	}

	Book(std::string t, std::string a, int y, std::string g, int p);
	void setTitle(std::string t);
	void setAuthor(std::string a);
	void setYear(int y);
	void setGenre(std::string g);
	void setPages(int p);
	std::string getTitle() const;
	std::string getAuthor() const;
	int getYear();
	std::string getGenre()const;
	int getPages();
	void toString();
	bool operator<(Book b) const;
	bool operator>(Book b) const;
	friend std::ostream& operator<< (std::ostream& out, Book b);
	void input();
};

void Book::input() {
	std::cout << "\n------Enter Book------\n";
	std::cout << "Title:";
	std::getline(std::cin >> std::ws, this->title);
	std::cout << "\nAuthor:";
	std::getline(std::cin >> std::ws, this->author);
	std::cout << "\nYear:";
	std::cin >> this->year;
	std::cout << "\nGenre:";
	std::getline(std::cin >> std::ws, this->genre);
	std::cout << "\nPages:";
	std::cin >> this->pages;
}

Book::Book(std::string t, std::string a, int y, std::string g, int p) {
	this->title = t;
	this->author = a;
	this->year = y;
	this->genre = g;
	this->pages = p;
}

void Book::setTitle(std::string t) {
	this->title = t;
}

void Book::setAuthor(std::string a) {
	this->author = a;
}

void Book::setYear(int y) {
	this->year = y;
}

void Book::setGenre(std::string g) {
	this->genre = g;
}

void Book::setPages(int p) {
	this->pages = p;
}

std::string Book::getTitle() const {
	return title;
}

std::string Book::getAuthor()const {
	return author;
}

int Book::getYear() {
	return year;
}

std::string Book::getGenre()const {
	return genre;
}

int Book::getPages() {
	return pages;
}

void Book::toString() {
	std::cout << "\n------BOOK-------\n";
	std::cout << "Title:" << this->title<<"\n";
	std::cout << "Author:" << this->author<<"\n";
	std::cout << "Year:" << this->year<<"\n";
	std::cout << "Genre:" << this->genre<<"\n";
	std::cout << "Pages:" << this->pages << "\n";
}

bool Book::operator<(Book b) const {
	if (year < b.year) {
		return true;
	}if (year == b.year) {
		return title < b.title;
	}
}

bool Book::operator>(Book b) const {
	if (year > b.year) {
		return true;
	}if (year == b.year) {
		return title > b.title;
	}
}

std::ostream& operator<<(std::ostream& out, Book b) {
	out << "\n------BOOK-------\n";
	out << "Title:" << b.title << "\n";
	out << "Author:" << b.author << "\n";
	out << "Year:" << b.year << "\n";
	out << "Genre:" << b.genre << "\n";
	out << "Pages:" << b.pages << "\n";
	return out;
}

class Library {
private:
	std::string name;
	int countbooks;
	std::map<Book, int>books;
public:
	void addBook();
	bool removeBook(Book b);
	std::string searchbyTitle(std::string t);
	std::vector <Book> searchbyAuthor(std::string a);
	std::vector<Book> searchbyGenre(std::string g);
	void getVector(std::vector<Book> b)const;
	int getSumofAll()const;
	std::multimap<int ,std::string >sortingbybought()const;
};

void Library::addBook() {
	Book b;
	b.input();
	this->countbooks++;
	books.insert({ b,0 });
}

bool Library::removeBook(Book b) {
	if (books.erase(b) == 0) {
		std::cout << "Book is not found\n";
		return false;
	}
	std::cout << "Book is removed\n";
	return true;
}

std::string Library::searchbyTitle(std::string t) {
	std::string result = "Not found";
	for (auto&i:books) {
		if (i.first.getTitle() == t) {
			result = "The book is found";
		}
	}
	return result;
}

std::vector <Book> Library::searchbyAuthor(std::string a) {
	std::vector<Book> result;
	for (auto& i : books) {
		if (i.first.getAuthor() == a) {
			result.push_back(i.first);
		}
	}
	return result;
}

std::vector<Book>Library::searchbyGenre(std::string g) {
	std::vector<Book> result;
	for (auto& i : books) {
		if (i.first.getGenre() == g) {
			result.push_back(i.first);
		}
	}
	return result;
}

void Library::getVector(std::vector<Book>b) const {
	for ( auto& i : b) {
		std::cout << "Title:" << i.getTitle() << "\n";
		std::cout << "Author:" << i.getAuthor() << "\n";
		std::cout << "Genre:" << i.getGenre() << "\n";
		std::cout << "Year:" << i.getYear() << "\n";
		std::cout << "Pages:" << i.getPages() << "\n";
	}
}

int Library::getSumofAll()const {
	int sum = 0;
	for (const auto& i : books) {
		sum += i.second;
	}
	return sum;
}

std::multimap<int, std::string>Library::sortingbybought()const {
	std::multimap<int, std::string> result;
	for (auto i : books) {
		result.insert({i.second ,i.first.getTitle()});
	}
	return result;
}


int main() {
	Library library;
	int choice;

	do {
		std::cout << "\n========== LIBRARY MENU ==========\n";
		std::cout << "1. Add Book\n";
		std::cout << "2. Remove Book\n";
		std::cout << "3. Search Book by Title\n";
		std::cout << "4. Search Books by Author\n";
		std::cout << "5. Search Books by Genre\n";
		std::cout << "6. Show Books by Author/Genre Search\n";
		std::cout << "7. Show Total Bought Books\n";
		std::cout << "8. Sort Books by Bought Count\n";
		std::cout << "0. Exit\n";
		std::cout << "Choose: ";

		std::cin >> choice;

		switch (choice) {

		case 1: {
			library.addBook();
			std::cout << "Book added successfully!\n";
			break;
		}

		case 2: {
			Book b;
			std::cout << "Enter book information to remove:\n";
			b.input();
			library.removeBook(b);
			break;
		}

		case 3: {
			std::string title;
			std::cout << "Enter title: ";
			std::getline(std::cin >> std::ws, title);

			std::cout << library.searchbyTitle(title) << "\n";
			break;
		}

		case 4: {
			std::string author;
			std::cout << "Enter author: ";
			std::getline(std::cin >> std::ws, author);

			std::vector<Book> result =
				library.searchbyAuthor(author);

			if (result.empty())
				std::cout << "Not found a Book with this author!";
			else
				library.getVector(result);
			break;
		}

		case 5: {
			std::string genre;
			std::cout << "Enter genre: ";
			std::getline(std::cin >> std::ws, genre);

			std::vector<Book> result =
				library.searchbyGenre(genre);
			if (result.empty())
				std::cout << "Not found a Book with this author!";
			else
				library.getVector(result);
			break;
		}

		case 6: {
			std::cout << "Choose search type:\n";
			std::cout << "1. Author\n";
			std::cout << "2. Genre\n";

			int type;
			std::cin >> type;

			if (type == 1) {
				std::string author;
				std::cout << "Enter author: ";
				std::getline(std::cin >> std::ws, author);

				library.getVector(
					library.searchbyAuthor(author));
			}
			else if (type == 2) {
				std::string genre;
				std::cout << "Enter genre: ";
				std::getline(std::cin >> std::ws, genre);

				library.getVector(
					library.searchbyGenre(genre));
			}
			else {
				std::cout << "Invalid search type!\n";
			}

			break;
		}

		case 7: {
			std::cout << "Total bought books: "
				<< library.getSumofAll() << "\n";
			break;
		}

		case 8: {
			auto result = library.sortingbybought();

			std::cout << "\nBooks sorted by bought count:\n";

			for (const auto& i : result) {
				std::cout << "Title: " << i.second
					<< " | Bought: " << i.first << "\n";
			}

			break;
		}

		case 0:
			std::cout << "Exiting program...\n";
			break;

		default:
			std::cout << "Invalid choice!\n";
		}

	} while (choice != 0);

	return 0;
}
