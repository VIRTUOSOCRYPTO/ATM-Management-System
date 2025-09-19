DROP DATABASE IF EXISTS atm_db;
CREATE DATABASE atm_db;
USE atm_db;

CREATE TABLE accounts (
    acc_no BIGINT PRIMARY KEY,   -- account number provided by C++ code
    name VARCHAR(100) NOT NULL,
    pin CHAR(4) NOT NULL,        -- strictly 4-digit PIN
    balance DOUBLE DEFAULT 0
);
