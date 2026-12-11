# Inventory Product Lookup & Ranking System

A menu-driven C++ console application for managing product inventory. It
uses a **Binary Search Tree (BST)** for inventory operations, **Binary
Search** for an alternative product lookup method, and **Heap Sort** to
rank products by price.

## Features

-   **Add products:** Store a product's ID, name, price, and stock
    quantity.
-   **Display inventory:** Show all products, ordered by product ID.
-   **Search using BST:** Find a product by its ID using the inventory's
    binary search tree.
-   **Search using Binary Search:** Sort a copy of the product list by
    ID and search it using binary search.
-   **Rank by price:** Use heap sort to display products from highest
    price to lowest price.
-   **Update products:** Change a product's price and stock quantity.
-   **Delete products:** Remove a product from the inventory.
-   **Input checks:** Reject duplicate product IDs and basic invalid
    product details, such as empty names or negative prices and stock
    quantities.

## Data Structure and Algorithms

  -----------------------------------------------------------------------
  Structure / Algorithm               Purpose
  ----------------------------------- -----------------------------------
  Binary Search Tree (BST)            Stores products using product ID as
                                      the key.

  BST insertion                       Adds a product at the correct
                                      position in the tree.

  BST search                          Finds a product by ID.

  BST deletion                        Removes a product while maintaining
                                      the BST structure.

  Inorder traversal                   Retrieves products in ascending
                                      order of ID.

  Binary Search                       Searches a product in a list sorted
                                      by ID.

  Heap Sort                           Sorts products by price; the
                                      program displays the result from
                                      highest to lowest.

  Vector                              Holds a temporary list of products
                                      for display, binary search, and
                                      sorting.
  -----------------------------------------------------------------------

### Product structure

Each product contains:

-   `id` --- unique product identifier.
-   `name` --- product name.
-   `price` --- product price.
-   `stock` --- available stock quantity.

## Requirements

-   A C++ compiler that supports **C++11 or later** (for example, g++).
-   A terminal or command prompt.

## How to Run

1.  Save the source code as `main.cpp`.
2.  Open a terminal in the folder containing `main.cpp`.
3.  Compile the program:

``` bash
g++ -std=c++11 -o inventory main.cpp
```

4.  Run the program:

**Windows**

``` bash
inventory.exe
```

**Linux / macOS**

``` bash
./inventory
```

## Menu Options

When the program starts, it displays the following menu:

``` text
1. Add Product
2. Display All Products
3. Search Product (BST)
4. Search Product (Binary Search)
5. Rank Products (Heap Sort)
6. Update Product
7. Delete Product
8. Exit
```

Choose an option by entering its number and follow the prompts.

## Example Workflow

1.  Select **1** and enter a product ID, name, price, and stock
    quantity.
2.  Select **2** to view all products.
3.  Select **3** or **4** and enter a product ID to search.
4.  Select **5** to view products ranked by price, highest first.
5.  Select **6** to update a product's price and stock.
6.  Select **7** to delete a product.
7.  Select **8** to exit.

## Project Structure

``` text
.
├── main.cpp
└── README.md
```

## Important Notes and Limitations

-   Inventory data is stored **in memory only**. It is not saved to a
    file or database, so all products are lost when the program exits.
-   Product IDs must be unique.
-   The BST is not self-balancing. Its performance depends on the order
    in which products are inserted.
-   Binary Search sorts a copy of the product list before searching, so
    that operation includes a sorting step.
-   Heap Sort also works on a copy of the product list; it changes the
    displayed ranking, not the inventory's stored order.
-   The program is a console-based learning project, not a
    database-backed inventory application.

## Concepts Demonstrated

This project demonstrates:

-   Structures and classes in C++.
-   Pointers and dynamic memory allocation.
-   Binary Search Tree operations.
-   Recursion and inorder traversal.
-   Vectors and sorting.
-   Binary Search.
-   Heap construction and Heap Sort.
-   Menu-driven programming and basic input validation.

## License

No license has been specified for this project. Add a license file if
you intend to distribute or reuse the project publicly.
