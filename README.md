# CSV2JSON

## Projects Goals

1. Create a CLI utility to quickly and easily produce a JSON file that maps a key field to a value field from an input CSV file.
2. Add a conversative memory mode that limits the memory required to run this utility by implementing strategies such as batching and being more proactive with freeing memory. This will enable large datasets to be easily processed.

## Hash Table Implementation

The hash table is one of the core data structures this utility relies on as it enables a key, from the specified key field to be uniquely\* mapped to a list of values, with very quick insertion and access.

### Hashing Algorithm

The algorithm that is currently being used to convert a string to a hash (an integer index for the hash table) is **Polynomial Rolling**.

It is a simple algorithm that works by multiplying each character in the string (the ASCII code it represents) by a decreasing power of a constant (131 is recommended for ASCII).

The performance of this algorithm is documented in [Current Performance section](#current-performance). It may be improved by an algorithm with more favourable characteristics in the future. However, the hash function is an abstraction on top of the actual hashing algorithm so that multiple hasing algorithms can be implemented, and one can be selected for use by specifying a certain `algorithm` argument. This also means in the case of a regression, the previous algorithm can be rolled back to easily.

### Key Linked List to Address Hash Collisions

In the case of a hash collision, where two or more different strings produce the same hash, the previous key's data will not be overwritten. This is because in this implementation of a hash table, each element in the hash table array is a pointer to a linked list of key nodes. So when a key maps to an index that another key already maps to, it is simply added to the end of the linked list.

Assuming the hash table has enough bins available (specified in the `makeHashTable` function) and the hashing algorithm has a good distribution, the size of these linked lists should be quite small (optimally of length 1), so the performance cost of linked list iteration should be minimal.

### Value Linked List

A necessary feature of CSV2JSON, is being able to map a single key field to multiple values which are associated with that key. Therefore, a list is required to store all the values associated with a given key. Given the keys are also stored as a list, this is what the overall data structure looks like visually:

![Hash table data structure diagram](./images/ht-data-structure.png)

In this example:

- hash "Key A" -> bin 0
- hash "Key B" -> bin 0
- hash "Key C" -> bin 4

### Current Performance

The performance of the **Polynomial Rolling** algorithm is not optimal, which is shown by the following result in testing, where 11% of the hash table bins contain 90% of the keys:

```
Number of keys per bin:
| Bins 0 to 89: 10
| Bins 90 to 179: 8
| Bins 180 to 269: 17
| Bins 270 to 359: 2
| Bins 360 to 449: 15
| Bins 450 to 539: 12
| Bins 540 to 629: 9
| Bins 630 to 719: 9
| Bins 720 to 809: 11
| Bins 810 to 899: 907
```

To achieve a more uniform distribution, a new hashing algorithm will probably be implemented in the future.
