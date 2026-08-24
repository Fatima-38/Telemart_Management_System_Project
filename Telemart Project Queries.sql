-- Create database Telemart

-- Create table for customers
CREATE TABLE Customer (
  CustomerID INT,
  Name VARCHAR(255) NOT NULL,
  Email VARCHAR(255) UNIQUE NOT NULL,
  Password VARCHAR(255) NOT NULL,
  Address VARCHAR(255) NOT NULL,
  Phone VARCHAR(20) NOT NULL,
  PRIMARY KEY (CustomerID)
);

-- Insert data into customers table
INSERT INTO Customer (CustomerID, Name, Email, Password, Address, Phone)
VALUES 
(1, 'Ahmad', 'ahmad145@gmail.com', '1121', 'Lahore', '03006421408'),
(2, 'Javaid', 'javaid11@gmail.com', '1224', 'Islamabad', '03656724568'),
(3, 'Ali', 'ali12@gmail.com', '1257', 'Gujranwala', '03996745342'),
(4, 'Bilal', 'bilal99@gmail.com', '1907', 'Gujrat', '03996767342'),
(5, 'Mustafa', 'mustafa233@gmail.com', '1200', 'Jehlum', '03945745342');

-- Create table for sellers
CREATE TABLE Sellers (
  SellerID INT,
  Name VARCHAR(255) NOT NULL,
  Email VARCHAR(255) UNIQUE NOT NULL,
  Phone VARCHAR(20) NOT NULL,
  Address VARCHAR(255) NOT NULL,
  PRIMARY KEY (SellerID)
);

-- Insert data into sellers table
INSERT INTO Sellers (SellerID, Name, Email, Phone, Address)
VALUES 
(1, 'Electronics Hub', 'electronics.hub@gmail.com', '03001234567', 'Lahore'),
(2, 'Fashion World', 'fashion.world@gmail.com', '03111234567', 'Karachi'),
(3, 'Tech Store', 'tech.store@gmail.com', '03221234567', 'Islamabad'),
(4, 'Jewelry Mart', 'jewelry.mart@gmail.com', '03331234567', 'Peshawar'),
(5, 'Clothing Store', 'clothing.store@gmail.com', '03441234567', 'Quetta');

-- Create table for products
CREATE TABLE Products (
  ProductID INT,
  ProductName VARCHAR(255) NOT NULL,
  Description VARCHAR(255) NOT NULL,
  Price DECIMAL(10, 2) NOT NULL,
  Quantity INT NOT NULL,
  Category VARCHAR(100) NOT NULL,
  SellerID INT,
  PRIMARY KEY (ProductID),
  FOREIGN KEY (SellerID) REFERENCES Sellers(SellerID)
);
-- Insert data into products table
INSERT INTO Products (ProductID, ProductName, Description, Price, Quantity, Category, SellerID)
VALUES 
(1, 'Apple iPhone', 'A high-end smartphone from Apple', 999.99, 10, 'Electronics', 1),
(2, 'Samsung TV', 'A 4K smart TV from Samsung', 1299.99, 5, 'Electronics', 1),
(3, 'Nike Shoes', 'A pair of running shoes from Nike', 79.99, 20, 'Fashion', 2),
(4, 'Sony Headphones', 'A pair of wireless headphones from Sony', 99.99, 15, 'Electronics', 1),
(5, 'Canon Camera', 'A DSLR camera from Canon', 499.99, 8, 'Electronics', 1),
(6, 'Dell Laptop', 'A high-performance laptop from Dell', 1499.99, 10, 'Electronics', 1),
(7, 'HP Printer', 'A wireless printer from HP', 99.99, 20, 'Electronics', 1),
(8, 'Samsung Watch', 'A smartwatch from Samsung', 299.99, 15, 'Electronics', 1),
(9, 'Nike Jacket', 'A waterproof jacket from Nike', 129.99, 25, 'Fashion', 2),
(10, 'Cotton T-Shirt', 'A comfortable cotton t-shirt for men', 19.99, 50, 'Clothing', 5),
(11, 'Dress', 'A beautiful lace dress for women', 49.99, 20, 'Clothing', 5),
(12, 'Gold Earrings', 'A pair of elegant gold earrings', 99.99, 10, 'Jewelry', 4),
(13, 'Silver Necklace', 'A stylish silver necklace', 79.99, 15, 'Jewelry', 4);

-- Create table for orders
CREATE TABLE Orders (
  OrderID INT,
  CustomerID INT NOT NULL,
  OrderDate DATE NOT NULL,
  Total DECIMAL(10, 2) NOT NULL,
  Status VARCHAR(50) NOT NULL,
  PRIMARY KEY (OrderID),
  FOREIGN KEY (CustomerID) REFERENCES Customer(CustomerID)
);

INSERT INTO Orders (OrderID, CustomerID, OrderDate, Total, Status)
VALUES 
(1, 1, '2023-02-20', 999.99, 'Pending'),
(2, 2, '2023-02-21', 79.99, 'Shipped'),
(3, 3, '2023-02-22', 1299.99, 'Pending'),
(4, 1, '2023-02-23', 99.99, 'Delivered'),
(5, 2, '2023-02-23', 999.99, 'Delivered');

-- Create table for order items
CREATE TABLE OrderItems (
  OrderItemID INT,
  OrderID INT NOT NULL,
  ProductID INT NOT NULL,
  Quantity INT NOT NULL,
  Price DECIMAL(10, 2) NOT NULL,
  PRIMARY KEY (OrderItemID),
  FOREIGN KEY (OrderID) REFERENCES Orders(OrderID),
  FOREIGN KEY (ProductID) REFERENCES Products(ProductID)
);

-- Insert data into order items table
INSERT INTO OrderItems (OrderItemID, OrderID, ProductID, Quantity, Price)
VALUES 
(1, 1, 1, 1, 999.99),
(2, 2, 3, 1, 79.99),
(3, 3, 2, 1, 1299.99),
(4, 4, 4, 1, 99.99),
(5, 5, 1, 1, 999.99);

-- Create table for carts
CREATE TABLE Carts (
  CartID INT,
  CustomerID INT,
  ProductID INT,
  Quantity INT NOT NULL,
  AddedDate DATE NOT NULL,
  PRIMARY KEY (CartID),
  FOREIGN KEY (CustomerID) REFERENCES Customer(CustomerID),
  FOREIGN KEY (ProductID) REFERENCES Products(ProductID)
);

-- Insert data into carts table
INSERT INTO Carts (CartID, CustomerID, ProductID, Quantity, AddedDate)
VALUES 
(1, 1, 1, 2, '2023-02-20'),
(2, 1, 2, 1, '2023-02-20'),
(3, 2, 3, 3, '2023-02-21'),
(4, 2, 1, 3, '2023-02-01'),
(5, 4, 3, 3, '2023-05-11');

-- Create table for payments
CREATE TABLE Payments (
  PaymentID INT,
  OrderID INT NOT NULL,
  PaymentMethod VARCHAR(100) NOT NULL,
  PaymentDate DATE NOT NULL,
  Amount DECIMAL(10, 2) NOT NULL,
  PRIMARY KEY (PaymentID),
  FOREIGN KEY (OrderID) REFERENCES Orders(OrderID)
);

-- Insert data into payments table
INSERT INTO Payments (PaymentID, OrderID, PaymentMethod, PaymentDate, Amount)
VALUES 
(1, 1, 'Credit Card', '2023-02-20', 999.99),
(2, 2, 'Cash on delivery', '2023-02-21', 79.99),
(3, 3, 'Credit Card', '2023-02-22', 1299.99),
(4, 4, 'Cash on delivery', '2023-02-23', 99.99),
(5, 5, 'JazzCash', '2023-05-11', 999.99);

-- Create table for reviews
CREATE TABLE Reviews (
  ReviewID INT,
  ProductID INT,
  CustomerID INT,
  Rating DECIMAL(3, 2) NOT NULL,
  ReviewText VARCHAR(255) NOT NULL,
  ReviewDate DATE NOT NULL,
  PRIMARY KEY (ReviewID),
  FOREIGN KEY (ProductID) REFERENCES Products(ProductID),
  FOREIGN KEY (CustomerID) REFERENCES Customer(CustomerID)
);

-- Insert data into reviews table
INSERT INTO Reviews (ReviewID, ProductID, CustomerID, Rating, ReviewText, ReviewDate)
VALUES 
(1, 1, 1, 4.5, 'Great product!', '2023-02-20'),
(2, 2, 2, 3.0, 'Average product.', '2023-02-21'),
(3, 1, 3, 5.0, 'Excellent product!', '2023-02-22'),
(4, 5, 4, 1.0, 'Poor product!', '2023-05-11'),
(5, 3, 5, 4.0, 'Good product!', '2023-05-12');


SELECT * FROM Payments;
SELECT * FROM Orders;
SELECT * FROM OrderItems;
SELECT * FROM Customer;
SELECT * FROM Products;
SELECT * FROM Carts;
SELECT * FROM Reviews;
SELECT * FROM Sellers;

--DROP TABLE Payments;
--DROP TABLE OrderItems;
--DROP TABLE Orders;
--DROP TABLE Products;
--DROP TABLE Customer;
--DROP TABLE Carts;
--DROP TABLE Reviews;
--DROP TABLE Sellers;

SELECT AVG(rating) AS Averagerating
FROM Reviews;


SELECT * FROM Products
WHERE ProductName LIKE '%Apple%';

DELETE FROM Reviews WHERE reviewID = 1;

SELECT Customers.*, Orders.* FROM Customer AS Customers
LEFT OUTER JOIN Orders
ON Customers.CustomerID = Orders.CustomerID;

SELECT * FROM Orders
INNER JOIN Customer AS Customers
ON Orders.CustomerID = Customers.CustomerID;

SELECT ProductName FROM Products;
SELECT Products.ProductName, SUM(OrderItems.Quantity * OrderItems.Price) AS TotalSales
FROM OrderItems
JOIN Products
ON OrderItems.ProductID = Products.ProductID
GROUP BY Products.ProductName;

SELECT Products.ProductName, SUM(OrderItems.Quantity * OrderItems.Price) AS TotalSales
FROM OrderItems
JOIN Products
ON OrderItems.ProductID = Products.ProductID
GROUP BY Products.ProductName
HAVING SUM(OrderItems.Quantity * OrderItems.Price) > 1000;

SELECT Customers.*
FROM Customer AS Customers
WHERE Customers.CustomerID IN (
  SELECT Orders.CustomerID
  FROM Orders
  WHERE Orders.Total > 1000
);0

UPDATE Products
SET Price = 999.99
WHERE ProductID = 1;

SELECT Orders.OrderID, Orders.CustomerID, Customer.Name 
FROM Orders LEFT JOIN Customer
ON Orders.CustomerID = Customer.CustomerID;

SELECT Products.ProductName, OrderItems.Quantity
FROM OrderItems
RIGHT JOIN Products
ON OrderItems.ProductID = Products.ProductID;

SELECT Orders.OrderID, Customer.CustomerID, Customer.Name
FROM Orders
FULL OUTER JOIN Customer
ON Orders.CustomerID = Customer.CustomerID;

SELECT ProductID, AVG(Rating) AS AverageRating
FROM Reviews
GROUP BY ProductID
ORDER BY AverageRating DESC
LIMIT 5;

SELECT * FROM Orders
WHERE Status LIKE 'Pending';

SELECT * FROM Sellers
WHERE Email LIKE '%gmail%';

SELECT * FROM Customer
WHERE Address LIKE '%Lahore%';

SELECT * FROM Products
WHERE ProductName LIKE 'A%';

SELECT CustomerID, COUNT(OrderID) AS NumberOfOrders
FROM Orders
GROUP BY CustomerID
HAVING COUNT(OrderID) > 1;

SELECT 
  (SELECT AVG(Price) FROM Products) AS AveragePrice,
  (SELECT AVG(Total) FROM Orders) AS AverageOrderTotal;

SELECT COUNT(*) AS TotalCustomers
FROM Customer;

SELECT COUNT(*) AS TotalOrders
FROM Orders;

SELECT COUNT(*) AS TotalProducts
FROM Products;

SELECT COUNT(*) AS NumberOfOrders FROM Orders
WHERE CustomerID = 1;

SELECT Category, COUNT(*) AS NumberOfProducts
FROM Products
GROUP BY Category;

ALTER TABLE Customer
ADD COLUMN DateOfBirth DATE;

ALTER TABLE Customer
RENAME COLUMN Address TO CustomerAddress;

TRUNCATE TABLE Carts;

TRUNCATE TABLE Reviews;

TRUNCATE TABLE OrderItems;

