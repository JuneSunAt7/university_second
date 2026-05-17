Book parse_book(const std::string& data) {
    std::istringstream iss(data);
    std::vector<std::string> tokens;
    std::string token;
    while (std::getline(iss, token)) {
        tokens.push_back(token);
    }

    Book book;
    book.title = tokens[0];
    book.author = tokens[1];
    book.genre = tokens[2];
    book.year = std::stoi(tokens[3]);
    book.pages = std::stoi(tokens[4]);
    book.rating = std::stod(tokens[5]);

    for (size_t i = 6; i < tokens.size(); ++i) {
        book.reviews.push_back(tokens[i]);
    }
    return book;
}

auto books = create_data_source()
| std::views::transform(parse_book)
| std::ranges::to<std::vector>();


// 7.2.3
int high_rated_count = std::count_if(books.begin(), books.end(),
    [](const Book& b) { return b.rating > 4.0; });

// 7.2.4

int high_rated_count = std::count_if(books.begin(), books.end(),
    [](const Book& b) { return b.rating > 4.0; });


// 7.2.5

//Dystopian
auto dystopian_book = std::find_if(books.begin(), books.end(),
    [](const Book& b) { return b.genre == "Dystopian"; });

// 7.2.5

auto new_end = std::remove_if(books.begin(), books.end(),
    [](const Book& b) { return b.year < 1900; });
books.erase(new_end, books.end());

// 7.2.6
auto new_end = std::remove_if(books.begin(), books.end(),
    [](const Book& b) { return b.year < 1900; });
books.erase(new_end, books.end());

// 7.2.7

std::sort(books.begin(), books.end(),
    [](const Book& a, const Book& b) { return a.pages < b.pages; });


// 7.2.8
std::sort(books.begin(), books.end(),
    [](const Book& a, const Book& b) { return a.title < b.title; });

bool exists = std::binary_search(books.begin(), books.end(), Book{ "1984", "", "", 0, 0, 0, {} },
    [](const Book& a, const Book& b) { return a.title < b.title; });

// 7.2.9

bool no_low_rated = std::none_of(books.begin(), books.end(),
    [](const Book& b) { return b.rating < 3.0; });

// 7.2.10

int total_pages = std::accumulate(books.begin(), books.end(), 0,
    [](int sum, const Book& b) { return sum + b.pages; });

// 7.2.11

auto min_pages_book = std::min_element(books.begin(), books.end(),
    [](const Book& a, const Book& b) { return a.pages < b.pages; });

// 7.2.12

auto even_events = std::views::iota(1)
auto even_events = std::views::iota(1)
| std::views::filter([](int id) { return id % 2 == 0; })
| std::views::take(20);

// 7.2.13

auto squares = std::views::iota(1)
| std::views::transform([](int n) { return n * n; })
| std::views::take(15);

// 7.2.14
auto cubed_evens = std::views::iota(1)
| std::views::filter([](int n) { return n % 2 == 0; })
| std::views::transform([](int n) { return n * n * n; })
| std::views::take(10);

// 7.2.15
auto seq = std::views::iota(1)
| std::views::take_while([](int n) { return n * n < 500; });

// 7.2.16

auto events = std::views::iota(1)
| std::views::drop(10)
| std::views::filter([](int id) { return id % 2 == 0; })
| std::views::take(20);

// 7.2.17

auto filtered = std::views::iota(1)
| std::views::filter([](int id) { return id % 3 != 0; })
| std::views::take(20);

// 7.2.18

auto result = std::views::iota(1)
| std::views::filter([](int n) { return n % 2 == 0; })
| std::views::take_while([](int n) { return n * n < 1000; });

// 7.2.20
auto result = std::views::iota(1)
| std::views::filter([](int n) { return n % 2 == 0; })
| std::views::take_while([](int n) { return n * n < 1000; });