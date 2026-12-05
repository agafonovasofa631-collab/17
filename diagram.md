classDiagram
    class LibraryItem {
        <<abstract>>
        #string title
        #string genre
        #int year
        +LibraryItem(string t, string g, int y)
        +virtual ~LibraryItem()
        +getType()* string
        +printInfo()* void
        +serialize()* string
        +getTitle() string
        +getGenre() string
        +getYear() int
        +getDurationOrPages()* int
    }
    class Book {
        -int pages
        +Book(string t, string g, int y, int p)
        +getType() string
        +printInfo() void
        +serialize() string
        +getDurationOrPages() int
    }

    class DVD {
        -int duration
        +DVD(string t, string g, int y, int d)
        +getType() string
        +printInfo() void
        +serialize() string
        +getDurationOrPages() int
    }

    class Magazine {
        -int issue
        +Magazine(string t, string g, int y, int i)
        +getType() string
        +printInfo() void
        +serialize() string
        +getDurationOrPages() int
    }

   
    class LibraryManager {
        -vector~shared_ptr~LibraryItem~~ items
        +addItem(shared_ptr~LibraryItem~ item) void
        +printAll() void
        +sortByYear() void
        +sortByTitle() void
        +sortByDurationOrPages() void
        +searchByTitle(string query) void
        +saveToFile(string filename) void
        +loadFromFile(string filename) void
    }

    
    LibraryItem <|-- Book
    LibraryItem <|-- DVD
    LibraryItem <|-- Magazine

   
    LibraryManager o-- LibraryItem : contains
