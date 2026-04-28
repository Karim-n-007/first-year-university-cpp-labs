#pragma once

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <functional>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>
#include <variant>
#include <memory>
#include <iostream>
#include <iterator>


template <typename Key, typename Value>
struct KV {
    Key key;
    Value value;
};

template <typename Base, typename Joined>
struct JoinResult {
    Base base;
    std::optional<Joined> joined;

    bool operator==(const JoinResult& other) const {
        return base == other.base && joined == other.joined;
    }
};


template <typename Container>
class DataFlowRange {
public:
    using ContainerType = std::remove_reference_t<Container>;
    using value_type = typename ContainerType::value_type;
    using iterator = typename ContainerType::iterator;
    using const_iterator = typename ContainerType::const_iterator;

    explicit DataFlowRange(Container&& container)
        : container_(std::forward<Container>(container)) {
    }

    iterator begin() {
        return std::begin(container_);
    }

    iterator end() {
        return std::end(container_);
    }

    const_iterator begin() const {
        return std::cbegin(container_);
    }

    const_iterator end() const {
        return std::cend(container_);
    }

private:
    Container container_;
};

template <typename Container>
auto AsDataFlow(Container&& container) {
    return DataFlowRange<Container>(std::forward<Container>(container));
}


template <typename BaseRange, typename Predicate>
class FilteredRange {
public:
    class iterator {
        using BaseIterator = decltype(std::declval<BaseRange>().begin());

        BaseIterator current_;
        BaseIterator end_;
        Predicate predicate_;

    public:
        iterator(BaseIterator begin, BaseIterator end, Predicate predicate)
            : current_(begin), end_(end), predicate_(predicate) {
            skip_non_matching();
        }

        bool operator==(const iterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

        auto operator*() const {
            return *current_;
        }

        iterator& operator++() {
            ++current_;
            skip_non_matching();
            return *this;
        }

    private:
        void skip_non_matching() {
            while (current_ != end_ && !predicate_(*current_)) {
                ++current_;
            }
        }
    };

    FilteredRange(BaseRange base, Predicate predicate)
        : base_(std::move(base)), predicate_(std::move(predicate)) {
    }

    auto begin() {
        return iterator(std::begin(base_), std::end(base_), predicate_);
    }

    auto end() {
        return iterator(std::end(base_), std::end(base_), predicate_);
    }

private:
    BaseRange base_;
    Predicate predicate_;
};

template <typename Predicate>
auto Filter(Predicate predicate) {
    return [predicate](auto&& base) {
        return FilteredRange<std::decay_t<decltype(base)>, Predicate>(
            std::forward<decltype(base)>(base), predicate
        );
    };
}


template <typename BaseRange, typename Func>
class TransformedRange {
public:
    class iterator {
        using BaseIterator = decltype(std::declval<BaseRange>().begin());

        BaseIterator current_;
        Func func_;

    public:
        iterator(BaseIterator current, Func func)
            : current_(current), func_(func) {
        }

        bool operator==(const iterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

        auto operator*() const {
            return func_(*current_);
        }

        iterator& operator++() {
            ++current_;
            return *this;
        }
    };

    TransformedRange(BaseRange base, Func func)
        : base_(std::move(base)), func_(std::move(func)) {
    }

    auto begin() {
        return iterator(std::begin(base_), func_);
    }

    auto end() {
        return iterator(std::end(base_), func_);
    }

private:
    BaseRange base_;
    Func func_;
};

template <typename Func>
auto Transform(Func func) {
    return [func](auto&& base) {
        return TransformedRange<std::decay_t<decltype(base)>, Func>(
            std::forward<decltype(base)>(base), func
        );
    };
}


template <typename BaseRange>
class SplitRange {
public:
    SplitRange(BaseRange base, std::string delimiters)
        : base_(std::move(base)), delimiters_(std::move(delimiters)) {
    }

    class iterator {
        using StreamIterator = decltype(std::declval<BaseRange>().begin());

        StreamIterator stream_iter_;
        StreamIterator stream_end_;
        std::string delimiters_;
        std::string current_token_;
        std::istream* current_stream_ = nullptr;
        bool is_end_ = false;

    public:
        iterator(StreamIterator begin, StreamIterator end, std::string delimiters)
            : stream_iter_(begin)
              , stream_end_(end)
              , delimiters_(std::move(delimiters)) {
            advance_to_next_token();
        }

        bool operator==(const iterator& other) const {
            if (is_end_ && other.is_end_) {
                return true;
            }
            if (is_end_ != other.is_end_) {
                return false;
            }
            return stream_iter_ == other.stream_iter_;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

        std::string operator*() const {
            return current_token_;
        }

        iterator& operator++() {
            advance_to_next_token();
            return *this;
        }

    private:
        void advance_to_next_token() {
            current_token_.clear();

            if (stream_iter_ == stream_end_) {
                is_end_ = true;
                return;
            }

            current_stream_ = &(*stream_iter_);
            bool found_delimiter = false;
            char c = '\0';

            while (true) {
                if (!current_stream_->get(c)) {
                    break;
                }
                if (delimiters_.find(c) != std::string::npos) {
                    found_delimiter = true;
                    continue;
                }
                else {
                    current_stream_->putback(c);
                    break;
                }
            }
            if (found_delimiter) {
                current_token_ = "";
                return;
            }

            while (true) {
                if (!current_stream_->get(c)) {
                    break;
                }
                if (delimiters_.find(c) != std::string::npos) {
                    break;
                }
                current_token_ += c;
            }

            if (current_stream_->eof() || !(*current_stream_)) {
                ++stream_iter_;
            }
        }
    };

    auto begin() {
        return iterator(std::begin(base_), std::end(base_), delimiters_);
    }

    auto end() {
        return iterator(std::end(base_), std::end(base_), delimiters_);
    }

private:
    BaseRange base_;
    std::string delimiters_;
};

inline auto Split(std::string delimiters) {
    return [delimiters]<typename T0>(T0&& base) {
        return SplitRange<std::decay_t<T0>>(
            std::forward<T0>(base), delimiters
        );
    };
}

template <typename BaseRange>
class OpenFilesRange {
public:
    class iterator {
        using PathIterator = decltype(std::declval<BaseRange>().begin());

        PathIterator current_;
        PathIterator end_;
        std::shared_ptr<std::ifstream> stream_;

    public:
        iterator(PathIterator current, PathIterator end)
            : current_(current), end_(end) {
            if (current_ != end_) {
                stream_ = std::make_shared<std::ifstream>(*current_);
            }
        }

        bool operator==(const iterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

        std::ifstream& operator*() const {
            return *stream_;
        }

        iterator& operator++() {
            ++current_;
            if (current_ != end_) {
                stream_ = std::make_shared<std::ifstream>(*current_);
            }
            else {
                stream_.reset();
            }
            return *this;
        }
    };

    explicit OpenFilesRange(BaseRange base)
        : base_(std::move(base)) {
    }

    auto begin() {
        return iterator(std::begin(base_), std::end(base_));
    }

    auto end() {
        return iterator(std::end(base_), std::end(base_));
    }

private:
    BaseRange base_;
};

inline auto OpenFiles() {
    return []<typename T0>(T0&& base) {
        return OpenFilesRange<std::decay_t<T0>>(std::forward<T0>(base));
    };
}


class DirRange {
    std::filesystem::path dir_path_;
    bool recursive_;

public:
    DirRange(std::filesystem::path dir_path, bool recursive)
        : dir_path_(std::move(dir_path)), recursive_(recursive) {
    }

    class iterator {
        using DirIterator = std::filesystem::directory_iterator;
        using RecursiveIterator = std::filesystem::recursive_directory_iterator;
        std::variant<DirIterator, RecursiveIterator> iter_;

    public:
        iterator(const std::filesystem::path& dir_path, bool recursive) {
            if (recursive) {
                iter_ = RecursiveIterator(dir_path);
            }
            else {
                iter_ = DirIterator(dir_path);
            }
        }

        iterator() = default;

        const std::filesystem::path& operator*() const {
            if (auto* dit = std::get_if<DirIterator>(&iter_)) {
                return (*dit)->path();
            }
            else if (auto* rit = std::get_if<RecursiveIterator>(&iter_)) {
                return (*rit)->path();
            }
            throw std::runtime_error("Invalid iterator");
        }

        iterator& operator++() {
            if (auto* dit = std::get_if<DirIterator>(&iter_)) {
                ++(*dit);
            }
            else if (auto* rit = std::get_if<RecursiveIterator>(&iter_)) {
                ++(*rit);
            }
            return *this;
        }

        bool operator==(const iterator& other) const {
            return iter_ == other.iter_;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
    };

    iterator begin() const {
        return iterator(dir_path_, recursive_);
    }

    static iterator end() {
        return {};
    }
};

inline auto Dir(const std::filesystem::path& path, bool recursive) {
    return DirRange(path, recursive);
}


template <typename OutputStream>
class OutAdapter {
    OutputStream& os_;

public:
    explicit OutAdapter(OutputStream& os) : os_(os) {
    }

    template <typename Range>
    void operator()(Range&& range) const {
        for (const auto& element : range) {
            os_ << element << '\n';
        }
    }
};

inline auto Out(std::ostream& os) {
    return OutAdapter<std::ostream>(os);
}


inline auto AsVector() {
    return [](auto&& range) {
        using T = std::decay_t<decltype(*std::begin(range))>;
        std::vector<T> result;
        for (auto&& element : range) {
            result.push_back(element);
        }
        return result;
    };
}


template <typename InitialValue, typename Aggregator, typename KeyExtractor>
auto AggregateByKey(InitialValue initial_value, Aggregator aggregator, KeyExtractor key_extractor) {
    return [initial_value, aggregator, key_extractor](auto&& range) {
        using Key = decltype(key_extractor(*std::begin(range)));
        using Value = std::decay_t<InitialValue>;
        std::unordered_map<Key, Value> map;
        std::vector<Key> order;

        for (auto&& element : range) {
            Key key = key_extractor(element);
            if (!map.count(key)) {
                map.emplace(key, initial_value);
                order.push_back(key);
            }
            aggregator(element, map[key]);
        }

        std::vector<std::pair<Key, Value>> result;
        result.reserve(order.size());
        for (const auto& key : order) {
            result.emplace_back(key, map[key]);
        }
        return AsDataFlow(std::move(result));
    };
}


template <typename RightRange, typename LeftKeyExtractor, typename RightKeyExtractor, typename LeftProjector, typename RightProjector>
auto Join(RightRange&& right_range,
          LeftKeyExtractor left_key_extractor,
          RightKeyExtractor right_key_extractor,
          LeftProjector left_projector,
          RightProjector right_projector) {
    return [=, right_range = std::forward<RightRange>(right_range)](auto&& left_range) {
        using LeftT = std::decay_t<decltype(*std::begin(left_range))>;
        using RightT = std::decay_t<decltype(*std::begin(right_range))>;
        using Key = decltype(left_key_extractor(std::declval<LeftT>()));
        using BaseT = decltype(left_projector(std::declval<LeftT>()));
        using JoinedT = decltype(right_projector(std::declval<RightT>()));

        std::unordered_multimap<Key, JoinedT> right_map;
        for (auto&& r_elem : right_range) {
            Key k = right_key_extractor(r_elem);
            right_map.emplace(k, right_projector(r_elem));
        }

        std::vector<JoinResult<BaseT, JoinedT>> result;
        for (auto&& l_elem : left_range) {
            Key k = left_key_extractor(l_elem);
            auto projected_base = left_projector(l_elem);

            auto range_equal = right_map.equal_range(k);
            if (range_equal.first == range_equal.second) {
                result.emplace_back(JoinResult<BaseT, JoinedT>{projected_base, std::nullopt});
            }
            else {
                for (auto it = range_equal.first; it != range_equal.second; ++it) {
                    result.emplace_back(JoinResult<BaseT, JoinedT>{projected_base, it->second});
                }
            }
        }

        return AsDataFlow(std::move(result));
    };
}

template <typename RightRange>
auto Join(RightRange&& right_range) {
    return Join(
        std::forward<RightRange>(right_range),
        [](const auto& kv) {
            return kv.key;
        },
        [](const auto& kv) {
            return kv.key;
        },
        [](const auto& kv) {
            return kv.value;
        },
        [](const auto& kv) {
            return kv.value;
        }
    );
}

template <typename RightRange, typename LeftKeyExtractor, typename RightKeyExtractor>
auto Join(RightRange&& right_range, LeftKeyExtractor left_key, RightKeyExtractor right_key) {
    return Join(
        std::forward<RightRange>(right_range),
        left_key,
        right_key,
        [](const auto& left) {
            return left;
        },
        [](const auto& right) {
            return right;
        }
    );
}


template <typename BaseRange>
class DropNulloptRange {
public:
    class iterator {
        using BaseIterator = decltype(std::declval<BaseRange>().begin());
        BaseIterator current_;
        BaseIterator end_;

        void skip_nullopt() {
            while (current_ != end_ && !current_->has_value()) {
                ++current_;
            }
        }

    public:
        iterator(BaseIterator current, BaseIterator end)
            : current_(current), end_(end) {
            skip_nullopt();
        }

        bool operator==(const iterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

        auto operator*() const {
            return *current_;
        }

        iterator& operator++() {
            ++current_;
            skip_nullopt();
            return *this;
        }
    };

    explicit DropNulloptRange(BaseRange base)
        : base_(std::move(base)) {
    }

    auto begin() {
        return iterator(std::begin(base_), std::end(base_));
    }

    auto end() {
        return iterator(std::end(base_), std::end(base_));
    }

private:
    BaseRange base_;
};

inline auto DropNullopt() {
    return [](auto&& base) {
        return DropNulloptRange<std::decay_t<decltype(base)>>(
            std::forward<decltype(base)>(base));
    };
}


template <typename TRange>
class SplitExpectedRanges {
public:
    using BaseRange = TRange;
    using ValueType = std::decay_t<decltype(*std::begin(std::declval<BaseRange&>()))>;

    class UnexpectedRange {
        std::shared_ptr<BaseRange> base_;

    public:
        explicit UnexpectedRange(std::shared_ptr<BaseRange> b) : base_(std::move(b)) {
        }

        class iterator {
            using base_iterator_t = decltype(std::declval<BaseRange>().begin());
            base_iterator_t current_;
            base_iterator_t end_;

            void skip() {
                while (current_ != end_ && (*current_).has_value()) {
                    ++current_;
                }
            }

        public:
            iterator(base_iterator_t begin, base_iterator_t end)
                : current_(begin), end_(end) {
                skip();
            }

            bool operator==(const iterator& other) const {
                return current_ == other.current_;
            }

            bool operator!=(const iterator& other) const {
                return !(*this == other);
            }

            auto operator*() const {
                return (*current_).error();
            }

            iterator& operator++() {
                ++current_;
                skip();
                return *this;
            }
        };

        auto begin() {
            return iterator(base_->begin(), base_->end());
        }

        auto end() {
            return iterator(base_->end(), base_->end());
        }
    };

    class GoodRange {
        std::shared_ptr<BaseRange> base_;

    public:
        explicit GoodRange(std::shared_ptr<BaseRange> b) : base_(std::move(b)) {
        }

        class iterator {
            using base_iterator_t = decltype(std::declval<BaseRange>().begin());
            base_iterator_t current_;
            base_iterator_t end_;

            void skip() {
                while (current_ != end_ && !(*current_).has_value()) {
                    ++current_;
                }
            }

        public:
            iterator(base_iterator_t begin, base_iterator_t end)
                : current_(begin), end_(end) {
                skip();
            }

            bool operator==(const iterator& other) const {
                return current_ == other.current_;
            }

            bool operator!=(const iterator& other) const {
                return !(*this == other);
            }

            auto operator*() const {
                return (*current_).value();
            }

            iterator& operator++() {
                ++current_;
                skip();
                return *this;
            }
        };

        auto begin() {
            return iterator(base_->begin(), base_->end());
        }

        auto end() {
            return iterator(base_->end(), base_->end());
        }
    };

    explicit SplitExpectedRanges(std::shared_ptr<BaseRange> base)
        : base_(std::move(base))
          , unexpected_(base_)
          , good_(base_) {
    }

    UnexpectedRange& get_unexpected() {
        return unexpected_;
    }

    GoodRange& get_good() {
        return good_;
    }

private:
    std::shared_ptr<BaseRange> base_;
    UnexpectedRange unexpected_;
    GoodRange good_;
};

inline auto SplitExpected() {
    return [](auto&& base) {
        using BaseRange = std::decay_t<decltype(base)>;
        using MySplit = SplitExpectedRanges<BaseRange>;

        auto sp = std::make_shared<BaseRange>(std::forward<decltype(base)>(base));

        MySplit splitted(sp);
        return std::make_pair(
            splitted.get_unexpected(),
            splitted.get_good()
        );
    };
}


template <typename OutputStream>
class WriteAdapter {
    OutputStream& os_;
    char delimiter_;

public:
    WriteAdapter(OutputStream& os, char delimiter)
        : os_(os), delimiter_(delimiter) {
    }

    template <typename Range>
    void operator()(Range&& range) const {
        bool first = true;
        for (const auto& element : range) {
            if (!first) {
                os_ << delimiter_;
            }
            os_ << element;
            first = false;
        }
        os_ << delimiter_;
    }
};

inline auto Write(std::ostream& os, char delimiter) {
    return WriteAdapter<std::ostream>(os, delimiter);
}


template <typename Range, typename Adaptor>
auto operator|(Range&& range, Adaptor&& adaptor) {
    return adaptor(std::forward<Range>(range));
}

template <typename BaseRange>
class CachingSplitRange {
public:
    using TokenType = std::string;

    CachingSplitRange(BaseRange base, const std::string& delimiters)
        : tokens_(std::make_shared<std::vector<TokenType>>()) {
        for (auto& stream : base) {
            while (true) {
                char c;
                bool foundDelimiter = false;
                while (stream.get(c)) {
                    if (delimiters.find(c) != std::string::npos) {
                        foundDelimiter = true;
                    }
                    else {
                        stream.putback(c);
                        break;
                    }
                }
                if (foundDelimiter) {
                    tokens_->emplace_back("");
                }

                std::string token;
                while (stream.get(c)) {
                    if (delimiters.find(c) != std::string::npos) {
                        break;
                    }
                    token.push_back(c);
                }

                if (!token.empty()) {
                    tokens_->push_back(std::move(token));
                }

                if (!stream.good()) {
                    stream.clear();
                    break;
                }
            }
            stream.seekg(0, std::ios::beg);
        }
    }

    class iterator {
        using VecIterator = typename std::vector<TokenType>::const_iterator;
        VecIterator current_;
        VecIterator end_;

    public:
        iterator(VecIterator b, VecIterator e) : current_(b), end_(e) {
        }

        bool operator==(const iterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

        auto operator*() const {
            return *current_;
        }

        iterator& operator++() {
            ++current_;
            return *this;
        }
    };

    iterator begin() const {
        return iterator(tokens_->begin(), tokens_->end());
    }

    iterator end() const {
        return iterator(tokens_->end(), tokens_->end());
    }

private:
    std::shared_ptr<std::vector<TokenType>> tokens_;
};

inline auto CachingSplit(std::string delimiters) {
    return [delimiters]<typename T0>(T0&& base) {
        using BaseRange = std::decay_t<T0>;
        return CachingSplitRange<BaseRange>(std::forward<BaseRange>(base), delimiters);
    };
}
