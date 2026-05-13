CREATE DATABASE IF NOT EXISTS banking_system;
USE banking_system;

CREATE TABLE IF NOT EXISTS accounts (
    account_id   INT            PRIMARY KEY AUTO_INCREMENT,
    name         VARCHAR(100)   NOT NULL,
    balance      DECIMAL(15, 2) NOT NULL DEFAULT 0.00,
    created_at   DATETIME       NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT chk_balance_non_negative CHECK (balance >= 0),
    CONSTRAINT chk_name_not_empty       CHECK (CHAR_LENGTH(TRIM(name)) > 0)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS transactions (
    transaction_id    INT            PRIMARY KEY AUTO_INCREMENT,
    account_id        INT            NOT NULL,
    type              ENUM('deposit', 'withdraw', 'transfer') NOT NULL,
    amount            DECIMAL(15, 2) NOT NULL,
    target_account_id INT            DEFAULT NULL,
    date_time         DATETIME       NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT fk_trans_account
        FOREIGN KEY (account_id) REFERENCES accounts(account_id)
        ON DELETE CASCADE,
    CONSTRAINT fk_trans_target
        FOREIGN KEY (target_account_id) REFERENCES accounts(account_id)
        ON DELETE SET NULL,
    CONSTRAINT chk_amount_positive CHECK (amount > 0),
    INDEX idx_account_id (account_id),
    INDEX idx_type (type),
    INDEX idx_date_time (date_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
