#include "HashSet.h"

#include <limits>
//#include <new>

StringHashSet::Node::Node(
    const std::string& inputValue,
    Node* nextNode)
    : value(inputValue),
      next(nextNode)
{
}

StringHashSet::StringHashSet()
    : buckets_(nullptr),
      bucketCount_(InitialBucketCount),
      elementCount_(0U)
{
    buckets_ = new (std::nothrow) Node*[bucketCount_]();

    if (buckets_ == nullptr)
    {
        bucketCount_ = 0U;
    }
}

StringHashSet::~StringHashSet()
{

   clear();
   delete[] buckets_;
   buckets_= nullptr;
   bucketCount_ = 0U;
}

bool StringHashSet::isInitialized() const
{
    return buckets_ != nullptr;
}

StringHashSet::InsertResult StringHashSet::insert(
    const std::string& value)
{
    if (buckets_ == nullptr || bucketCount_ == 0U)
    {
        return InsertResult::Error;
    }

    if (shouldRehash() && !rehash())
    {
        return InsertResult::Error;
    }

    const std::size_t bucketIndex =
        static_cast<std::size_t>(
            calculateHash(value) % bucketCount_);

    Node* current = buckets_[bucketIndex];

    while (current != nullptr)
    {
        if (current->value == value)
        {
            return InsertResult::AlreadyExists;
        }

        current = current->next;
    }

    Node* newNode = nullptr;

    try
    {
        newNode = new Node(value, buckets_[bucketIndex]);
    }
    catch (const std::bad_alloc&)
    {
        return InsertResult::Error;
    }

    buckets_[bucketIndex] = newNode;
    ++elementCount_;

    return InsertResult::Inserted;
}

std::uint64_t StringHashSet::calculateHash(
    const std::string& value)
{
    //64-bit FNV-1a hash algorithm.
    
    constexpr std::uint64_t OffsetBasis =
        UINT64_C(14695981039346656037);

    constexpr std::uint64_t Prime =
        UINT64_C(1099511628211);

    std::uint64_t hashValue = OffsetBasis;

    for (std::size_t index = 0U;
         index < value.length();
         ++index)
    {
        hashValue ^=
            static_cast<unsigned char>(value[index]);

        hashValue *= Prime;
    }

    return hashValue;
}

bool StringHashSet::shouldRehash() const
{
    // Rehash when the load factor reaches the maximum limit.
    
    return elementCount_ >=
           (bucketCount_ * MaximumLoadPercentage) / 100U;
}

bool StringHashSet::rehash()
{
    if (bucketCount_ >
        std::numeric_limits<std::size_t>::max() / 2U)
    {
        return false;
    }

    const std::size_t newBucketCount = bucketCount_ * 2U;

    Node** newBuckets =
        new (std::nothrow) Node*[newBucketCount]();

    if (newBuckets == nullptr)
    {
        return false;
    }

    // Relink existing nodes into the new bucket array.
    
    for (std::size_t index = 0U;
         index < bucketCount_;
         ++index)
    {
        Node* current = buckets_[index];

        while (current != nullptr)
        {
            Node* nextNode = current->next;

            const std::size_t newBucketIndex =
                static_cast<std::size_t>(
                    calculateHash(current->value) %
                    newBucketCount);

            current->next = newBuckets[newBucketIndex];
            newBuckets[newBucketIndex] = current;

            current = nextNode;
        }
    }

    delete[] buckets_;

    buckets_ = newBuckets;
    bucketCount_ = newBucketCount;

    return true;
}

void StringHashSet::clear()
{
    if (buckets_ == nullptr)
    {
        return;
    }

    for (std::size_t index = 0U;
         index < bucketCount_;
         ++index)
    {
        Node* current = buckets_[index];
        
        

        while (current != nullptr)
        {
            Node* nextNode = current->next;

            delete current;
            current = nextNode;
        }

        buckets_[index] = nullptr;
    }

    elementCount_ = 0U;
}
