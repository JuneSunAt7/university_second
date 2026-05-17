#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <execution>

struct Book {
    std::string title;
    std::string author;
    std::string genre;
    int year;
    int pages;
    double rating;
    std::vector<std::string> reviews;

    void add_review(const std::string& review) {
        reviews.push_back(review);
    }

    size_t review_count() const {
        return reviews.size();
    }

    bool has_keyword_in_reviews(const std::string& keyword) const {
        return std::any_of(reviews.begin(), reviews.end(), [&](const std::string& r) {
            return r.find(keyword) != std::string::npos;
            });
    }
};