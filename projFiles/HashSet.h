#ifndef HASH_SET_H
#define HASH_SET_H

//#include <cstddef>
//#include <cstdint>
#include <string>

class StringHashSet
{
public:
    enum class InsertResult
    {
        Error,
        AlreadyExists,
        Inserted
    };

    StringHashSet();
    ~StringHashSet();

    StringHashSet(const StringHashSet&) = delete;
    StringHashSet& operator=(const StringHashSet&) = delete;

    bool isInitialized() const;
    
    

    InsertResult insert(const std::string& value);

private:
    struct Node
    {
        explicit Node(
            const std::string& inputValue,
            Node* nextNode);

        std::string value;
        Node* next;
    };

    static constexpr std::size_t InitialBucketCount = 1024U;
    static constexpr std::size_t MaximumLoadPercentage = 75U;

    Node** buckets_;
    std::size_t bucketCount_;
    std::size_t elementCount_;

    static std::uint64_t calculateHash(
        const std::string& value);

    bool shouldRehash() const;

    bool rehash();

    void clear();
};

#endif