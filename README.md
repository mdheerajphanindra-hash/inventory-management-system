# 📦 Inventory Management System

A console-based Inventory Management System developed in **C** using **Doubly Linked Lists** and **File Handling**. The application allows users to manage products efficiently by adding, searching, updating, deleting, and selling inventory items while storing data persistently in a file.

---

## 🚀 Features

- ➕ Add new products
- 📋 Display all products
- 🔍 Search products by ID
- ✏️ Update product details
- ❌ Delete products
- 🛒 Sell products and update stock quantity
- 💾 Save inventory data to a file
- 📂 Load inventory data automatically on startup

---

## 🛠 Technologies Used

- C Programming
- Doubly Linked List
- File Handling
- Dynamic Memory Allocation

---

## 📂 Project Structure

```
inventory-management-system/
│
├── inventory_management.c
└── inventory.txt (generated automatically after saving data)
```

---

## ⚙️ How to Compile and Run

### Compile

```bash
gcc inventory_management.c -o inventory
```

### Run

**Windows**

```bash
inventory.exe
```

**Linux / macOS**

```bash
./inventory
```

---

## 📋 Menu Options

```
1. Add Product
2. Display Products
3. Search Product
4. Update Product
5. Delete Product
6. Sell Product
7. Save and Exit
```

---

## 📊 Product Information

Each product contains:

- Product ID
- Product Name
- Quantity
- Price

---

## 💡 Concepts Used

- Structures
- Doubly Linked Lists
- Dynamic Memory Allocation (`malloc`, `free`)
- Functions
- File Handling (`fopen`, `fscanf`, `fprintf`, `fclose`)
- Searching
- CRUD Operations

---

## 🎯 Learning Objectives

This project demonstrates:

- Inventory management using linked lists
- Data persistence using file handling
- Dynamic memory management in C
- Implementation of CRUD operations
- Menu-driven console applications

---

## 👨‍💻 Author

**Dheeraj**
