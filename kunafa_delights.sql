-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Host: 127.0.0.1
-- Generation Time: Jan 23, 2025 at 05:48 PM
-- Server version: 10.4.32-MariaDB
-- PHP Version: 8.2.12

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Database: `kunafa_delights`
--

-- --------------------------------------------------------

--
-- Table structure for table `add_on`
--

CREATE TABLE `add_on` (
  `AddOnID` int(11) NOT NULL,
  `AdminID` int(11) NOT NULL DEFAULT 1,
  `AddOn_Name` varchar(50) NOT NULL,
  `Price` float NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `add_on`
--

INSERT INTO `add_on` (`AddOnID`, `AdminID`, `AddOn_Name`, `Price`) VALUES
(1, 1, 'Nuts', 3.9),
(2, 1, 'Biscoff', 5),
(3, 1, 'Nutellaa', 4.9),
(7, 1, 'Callebout', 5.9),
(9, 1, 'Fruits', 4.9),
(10, 1, 'Cornflakes', 3.9);

-- --------------------------------------------------------

--
-- Table structure for table `admin`
--

CREATE TABLE `admin` (
  `AdminID` int(11) NOT NULL,
  `Username` varchar(20) NOT NULL,
  `Password` varchar(50) NOT NULL,
  `Name` varchar(100) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `admin`
--

INSERT INTO `admin` (`AdminID`, `Username`, `Password`, `Name`) VALUES
(1, 'Syiqin', 'admin123', 'Asyiqin');

-- --------------------------------------------------------

--
-- Table structure for table `customer`
--

CREATE TABLE `customer` (
  `CustomerID` int(11) NOT NULL,
  `Username` varchar(50) NOT NULL,
  `Password` varchar(20) NOT NULL,
  `Name` varchar(100) NOT NULL,
  `Contact_No` varchar(15) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `customer`
--

INSERT INTO `customer` (`CustomerID`, `Username`, `Password`, `Name`, `Contact_No`) VALUES
(1, 'Daus9', 'daus@01', 'Firdaus', '0123654789'),
(2, 'Milaa', 'mila@09', 'Syarmila', '0182359195'),
(3, 'ahmadd', 'abd2112', 'ahmad', '0192357788'),
(4, 'aliah', 'ali@001', 'Aliah', '0182359468'),
(5, 'mioi', '123456', 'mirul', '0182359195'),
(6, 'khairul76', '456789', 'mohd khairul ikhwan', '0108877996'),
(7, 'ekin', '123456', 'nurasyiqin', '0172673885'),
(8, 'Qissh', 'ina123', 'Qisthina', '0111578736'),
(9, 'farah', 'farah123', 'farah', '0126750238'),
(10, 'meera', 'abc123', 'Ameerah', '0178659345'),
(11, 'nadhir', '123456', 'Nadhir Nasar', '0178526495'),
(12, 'nuhaa', 'abc1234', 'Nuha Bahrin', '0182673845'),
(13, 'dratikah', '123456', 'Dr Atikah', '0124576954');

-- --------------------------------------------------------

--
-- Table structure for table `kunafa`
--

CREATE TABLE `kunafa` (
  `KunafaID` int(11) NOT NULL,
  `AdminID` int(11) NOT NULL DEFAULT 1,
  `Kunafa_Name` varchar(100) NOT NULL,
  `Price` float NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `kunafa`
--

INSERT INTO `kunafa` (`KunafaID`, `AdminID`, `Kunafa_Name`, `Price`) VALUES
(1, 1, 'Original Nabulsi Kunafa', 16.9),
(2, 1, 'Cheezy Kunafa', 18.9),
(3, 1, 'Creamy Kunafa', 21.9),
(4, 1, 'Slice Cheezy Kunafa', 15.9),
(10, 1, 'Slice Creamy Kunafa', 15.9),
(12, 1, 'Pistachio Callebaut Kunafa', 28.9),
(15, 1, 'Honeyy Cornflakes Kunafa', 27.9),
(16, 1, 'Red Velvet Cheese Kunafa', 25.9),
(18, 1, 'Tiramisuu Kunafa', 25.9),
(19, 1, 'Cheezy Kunafa', 18.9);

-- --------------------------------------------------------

--
-- Table structure for table `orders`
--

CREATE TABLE `orders` (
  `OrdersID` int(11) NOT NULL,
  `CustomerID` int(11) NOT NULL,
  `StaffID` int(11) DEFAULT NULL,
  `Order_Type` varchar(50) NOT NULL,
  `Location` varchar(100) NOT NULL,
  `Delivery_Time` varchar(9) DEFAULT NULL,
  `Delivery_Status` varchar(50) DEFAULT NULL,
  `Total_Amount` double NOT NULL,
  `Order_Status` varchar(50) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `orders`
--

INSERT INTO `orders` (`OrdersID`, `CustomerID`, `StaffID`, `Order_Type`, `Location`, `Delivery_Time`, `Delivery_Status`, `Total_Amount`, `Order_Status`) VALUES
(73, 1, 1, 'Delivery', 'Sasana Niaga', '12:15 PM', 'Delivered', 92.6, 'Completed'),
(74, 3, 1, 'Pickup', '', NULL, '', 24.8, 'Canceled'),
(75, 2, 2, 'Delivery', 'Kolej Satria', '10:15 AM', 'Delivered', 73.7, 'Completed'),
(76, 8, 2, 'Pickup', '', NULL, '', 55.6, 'Completed'),
(77, 5, 1, 'Delivery', 'Kolej Al-jazari', '02:20 PM', 'Delivered', 35.8, 'Completed'),
(81, 9, 1, 'Delivery', 'Sasana Niaga', '03:15 PM', 'Delivered', 29.9, 'Completed'),
(82, 6, 2, 'Delivery', 'Kolej Al-jazari', '05:20 PM', 'Pending', 97.5, 'Canceled'),
(83, 4, NULL, 'Pickup', '', NULL, '', 32.8, 'Cust Canceled'),
(84, 1, 1, 'Delivery', 'Sasana Niaga', '4:00 PM', 'Pending', 47.8, 'Cust Canceled'),
(86, 10, 8, 'Delivery', 'Kolej Satria', '3:15 PM', 'Delivered', 64.7, 'Completed'),
(87, 11, 8, 'Pickup', '', NULL, '', 26.9, 'Canceled'),
(88, 12, 1, 'Delivery', 'Kolej Satria', '03:30 PM', 'Delivered', 120.5, 'Ready'),
(89, 13, 1, 'Delivery', 'Library', '12:12 PM', 'Pending', 610, 'Canceled'),
(90, 7, NULL, 'Pickup', '', NULL, '', 29.8, 'Order Placed');

-- --------------------------------------------------------

--
-- Table structure for table `order_menu`
--

CREATE TABLE `order_menu` (
  `OrdersID` int(11) NOT NULL,
  `KunafaID` int(11) DEFAULT NULL,
  `K_Quantity` int(100) DEFAULT NULL,
  `AddOnID` int(11) DEFAULT NULL,
  `A_Quantity` int(100) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `order_menu`
--

INSERT INTO `order_menu` (`OrdersID`, `KunafaID`, `K_Quantity`, `AddOnID`, `A_Quantity`) VALUES
(73, 12, 2, NULL, NULL),
(73, 15, 1, NULL, NULL),
(73, NULL, NULL, 1, 1),
(74, 2, 1, NULL, NULL),
(74, NULL, NULL, 7, 1),
(75, 4, 1, NULL, NULL),
(75, 15, 1, NULL, NULL),
(76, 1, 2, NULL, NULL),
(76, 10, 1, NULL, NULL),
(76, NULL, NULL, 7, 1),
(77, 12, 1, NULL, NULL),
(77, NULL, NULL, 1, 1),
(82, 12, 2, NULL, NULL),
(82, 15, 1, NULL, NULL),
(82, NULL, NULL, 1, 1),
(82, NULL, NULL, 9, 1),
(83, 12, 1, NULL, NULL),
(83, NULL, NULL, 1, 1),
(84, 1, 1, NULL, NULL),
(84, 15, 1, NULL, NULL),
(86, 12, 2, NULL, NULL),
(86, NULL, NULL, 1, 1),
(88, 12, 2, NULL, NULL),
(88, 15, 2, NULL, NULL),
(88, NULL, NULL, 1, 1),
(89, 18, 10, NULL, NULL),
(89, 16, 10, NULL, NULL),
(89, NULL, NULL, 1, 10),
(89, NULL, NULL, 2, 10),
(90, 18, 1, NULL, NULL),
(90, NULL, NULL, 1, 1);

-- --------------------------------------------------------

--
-- Table structure for table `payment`
--

CREATE TABLE `payment` (
  `PaymentID` int(11) NOT NULL,
  `OrdersID` int(11) NOT NULL,
  `CustomerID` int(11) NOT NULL,
  `Type` varchar(100) NOT NULL,
  `Amount` double NOT NULL,
  `Payment_Status` varchar(50) NOT NULL,
  `PaymentDate` date NOT NULL DEFAULT current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `payment`
--

INSERT INTO `payment` (`PaymentID`, `OrdersID`, `CustomerID`, `Type`, `Amount`, `Payment_Status`, `PaymentDate`) VALUES
(19, 81, 9, 'Debit Card', 29.9, 'Paid', '2024-12-29'),
(20, 73, 1, 'Debit Card', 92.6, 'Paid', '2025-01-17'),
(22, 75, 2, 'Debit Card', 73.7, 'Paid', '2025-01-17'),
(27, 77, 5, 'Debit Card', 35.8, 'Paid', '2025-01-17'),
(28, 74, 3, 'Cash', 24.8, 'Paid', '2025-01-17'),
(29, 76, 8, 'Cash', 55.6, 'Paid', '2025-01-17'),
(30, 82, 6, 'Debit Card', 97.5, 'Paid', '2025-01-17'),
(31, 83, 4, 'Cash', 32.8, 'Paid', '2025-01-19'),
(32, 84, 1, 'Debit Card', 47.8, 'Paid', '2025-01-19'),
(33, 86, 10, 'Debit Card', 64.7, 'Paid', '2025-01-19'),
(34, 87, 11, 'Cash', 26.9, 'Paid', '2025-01-19'),
(35, 88, 12, 'Debit Card', 120.5, 'Paid', '2025-01-20'),
(36, 89, 13, 'Debit Card', 610, 'Paid', '2025-01-21'),
(37, 90, 7, 'Cash', 29.8, 'Paid', '2025-01-24');

-- --------------------------------------------------------

--
-- Table structure for table `staff`
--

CREATE TABLE `staff` (
  `StaffID` int(11) NOT NULL,
  `AdminID` int(11) NOT NULL DEFAULT 1,
  `Username` varchar(20) NOT NULL,
  `Password` varchar(20) NOT NULL,
  `Name` varchar(100) NOT NULL,
  `Contact_No` varchar(15) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `staff`
--

INSERT INTO `staff` (`StaffID`, `AdminID`, `Username`, `Password`, `Name`, `Contact_No`) VALUES
(1, 1, 'piqa', 'piqa123', 'Syafiqah', '0112536478'),
(2, 1, 'mirull', 'mirul@00', 'Amirul Aqil', '0183607845'),
(7, 1, 'sakinaah', 'sakinah@01', 'Sakinah Iskandar', '0124532015'),
(8, 1, 'haqeeem', 'haqeem@01', 'Haqeem', '01234532514'),
(9, 1, 'qilahh', '124153', 'Aqilah', '0114257895');

--
-- Indexes for dumped tables
--

--
-- Indexes for table `add_on`
--
ALTER TABLE `add_on`
  ADD PRIMARY KEY (`AddOnID`),
  ADD KEY `fk_admin_addon` (`AdminID`);

--
-- Indexes for table `admin`
--
ALTER TABLE `admin`
  ADD PRIMARY KEY (`AdminID`);

--
-- Indexes for table `customer`
--
ALTER TABLE `customer`
  ADD PRIMARY KEY (`CustomerID`);

--
-- Indexes for table `kunafa`
--
ALTER TABLE `kunafa`
  ADD PRIMARY KEY (`KunafaID`),
  ADD KEY `fk_admin_kunafa` (`AdminID`);

--
-- Indexes for table `orders`
--
ALTER TABLE `orders`
  ADD PRIMARY KEY (`OrdersID`),
  ADD KEY `fk_order_cust` (`CustomerID`),
  ADD KEY `fk_order_staff` (`StaffID`);

--
-- Indexes for table `order_menu`
--
ALTER TABLE `order_menu`
  ADD KEY `fk_om_ordersid` (`OrdersID`),
  ADD KEY `fk_om_kunafaid` (`KunafaID`),
  ADD KEY `fk_om_addonid` (`AddOnID`);

--
-- Indexes for table `payment`
--
ALTER TABLE `payment`
  ADD PRIMARY KEY (`PaymentID`),
  ADD KEY `fk_cust` (`CustomerID`),
  ADD KEY `fk_ordeid` (`OrdersID`);

--
-- Indexes for table `staff`
--
ALTER TABLE `staff`
  ADD PRIMARY KEY (`StaffID`),
  ADD KEY `fk_admin` (`AdminID`);

--
-- AUTO_INCREMENT for dumped tables
--

--
-- AUTO_INCREMENT for table `add_on`
--
ALTER TABLE `add_on`
  MODIFY `AddOnID` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=12;

--
-- AUTO_INCREMENT for table `admin`
--
ALTER TABLE `admin`
  MODIFY `AdminID` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=2;

--
-- AUTO_INCREMENT for table `customer`
--
ALTER TABLE `customer`
  MODIFY `CustomerID` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=14;

--
-- AUTO_INCREMENT for table `kunafa`
--
ALTER TABLE `kunafa`
  MODIFY `KunafaID` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=20;

--
-- AUTO_INCREMENT for table `orders`
--
ALTER TABLE `orders`
  MODIFY `OrdersID` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=91;

--
-- AUTO_INCREMENT for table `payment`
--
ALTER TABLE `payment`
  MODIFY `PaymentID` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=38;

--
-- AUTO_INCREMENT for table `staff`
--
ALTER TABLE `staff`
  MODIFY `StaffID` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=11;

--
-- Constraints for dumped tables
--

--
-- Constraints for table `add_on`
--
ALTER TABLE `add_on`
  ADD CONSTRAINT `fk_admin_addon` FOREIGN KEY (`AdminID`) REFERENCES `admin` (`AdminID`);

--
-- Constraints for table `kunafa`
--
ALTER TABLE `kunafa`
  ADD CONSTRAINT `fk_admin_kunafa` FOREIGN KEY (`AdminID`) REFERENCES `admin` (`AdminID`);

--
-- Constraints for table `orders`
--
ALTER TABLE `orders`
  ADD CONSTRAINT `fk_order_cust` FOREIGN KEY (`CustomerID`) REFERENCES `customer` (`CustomerID`),
  ADD CONSTRAINT `fk_order_staff` FOREIGN KEY (`StaffID`) REFERENCES `staff` (`StaffID`);

--
-- Constraints for table `order_menu`
--
ALTER TABLE `order_menu`
  ADD CONSTRAINT `fk_om_addonid` FOREIGN KEY (`AddOnID`) REFERENCES `add_on` (`AddOnID`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_om_kunafaid` FOREIGN KEY (`KunafaID`) REFERENCES `kunafa` (`KunafaID`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_om_ordersid` FOREIGN KEY (`OrdersID`) REFERENCES `orders` (`OrdersID`);

--
-- Constraints for table `payment`
--
ALTER TABLE `payment`
  ADD CONSTRAINT `fk_cust` FOREIGN KEY (`CustomerID`) REFERENCES `customer` (`CustomerID`),
  ADD CONSTRAINT `fk_ordeid` FOREIGN KEY (`OrdersID`) REFERENCES `orders` (`OrdersID`);

--
-- Constraints for table `staff`
--
ALTER TABLE `staff`
  ADD CONSTRAINT `fk_admin` FOREIGN KEY (`AdminID`) REFERENCES `admin` (`AdminID`);
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
