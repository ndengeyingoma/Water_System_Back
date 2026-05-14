<?php
/*
 * get-stats.php - Get system statistics for dashboard
 */

header('Content-Type: application/json');
include 'config.php';

// Get total users
$users_sql = "SELECT COUNT(*) as total FROM users WHERE is_active = 1";
$users_result = $conn->query($users_sql);
$total_users = $users_result->fetch_assoc()['total'];

// Get total water sold - FIXED: Handle NULL
$water_sql = "SELECT COALESCE(SUM(total_water_used), 0) as total FROM users";
$water_result = $conn->query($water_sql);
$total_water = floatval($water_result->fetch_assoc()['total']);

// Get total revenue - FIXED: Handle NULL
$revenue_sql = "SELECT COALESCE(SUM(cost), 0) as total FROM transactions";
$revenue_result = $conn->query($revenue_sql);
$total_revenue = floatval($revenue_result->fetch_assoc()['total']);

// Get all users
$users_list_sql = "SELECT uid, name, balance, total_water_used, is_active FROM users ORDER BY name";
$users_list_result = $conn->query($users_list_sql);

$users = [];
while ($row = $users_list_result->fetch_assoc()) {
    $users[] = [
        "uid" => $row['uid'],
        "name" => $row['name'],
        "balance" => floatval($row['balance']),
        "total_water_used" => floatval($row['total_water_used']),
        "is_active" => $row['is_active'] == 1
    ];
}

// Get recent transactions (last 10)
$transactions_sql = "SELECT uid, liters, cost, balance_after, timestamp 
                     FROM transactions 
                     ORDER BY timestamp DESC 
                     LIMIT 10";
$transactions_result = $conn->query($transactions_sql);

$transactions = [];
while ($row = $transactions_result->fetch_assoc()) {
    $transactions[] = [
        "uid" => $row['uid'],
        "liters" => floatval($row['liters']),
        "cost" => floatval($row['cost']),
        "balance_after" => floatval($row['balance_after']),
        "timestamp" => $row['timestamp']
    ];
}

// Get price per liter from settings
$price_sql = "SELECT setting_value FROM settings WHERE setting_name = 'price_per_liter'";
$price_result = $conn->query($price_sql);
$price_per_liter = 1.0;
if ($price_result && $price_result->num_rows > 0) {
    $price_per_liter = floatval($price_result->fetch_assoc()['setting_value']);
}

// Return JSON response - All numbers are now proper floats!
echo json_encode([
    "status" => "success",
    "total_users" => intval($total_users),
    "total_water" => $total_water,
    "total_revenue" => $total_revenue,
    "price_per_liter" => $price_per_liter,
    "users" => $users,
    "transactions" => $transactions
], JSON_NUMERIC_CHECK);

$conn->close();
?>