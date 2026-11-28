# Design an Online Bookstore

### Functional Requirements
- Search for a book
	- User should be able to search books in the system on various criteria such as title, author
- Read a book
	- A user should be able to read it online
- Concurrency Constraints
	- Only user can interact with the system at a time
	- One use can have only one active book at any time

### Entities
- Book
- BookStatus
- User

### Relationships
- Book -> User
- Book -> BookStatus<<