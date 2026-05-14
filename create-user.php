<?php
header('Content-Type: application/json');
include 'config.php';

$uid = $_POST['uid'] ?? '';
$name = $_POST['name'] ?? 'New User';
$initial_balance = floatval($_POST['balance'] ?? 2000);

if (empty($uid)) {
    echo json_encode(["status" => "error", "message" => "UID is required"]);
    exit;
}

// Check if user already exists
$check_sql = "SELECT uid FROM users WHERE uid = ?";
$check_stmt = $conn->prepare($check_sql);
$check_stmt->bind_param("s", $uid);
$check_stmt->execute();
$result = $check_stmt->get_result();

if ($result->num_rows > 0) {
    echo json_encode(["status" => "error", "message" => "User already exists"]);
    exit;
}

// Create new user
$sql = "INSERT INTO users (uid, name, balance, is_active) VALUES (?, ?, ?, 1)";
$stmt = $conn->prepare($sql);
$stmt->bind_param("ssd", $uid, $name, $initial_balance);

if ($stmt->execute()) {
    echo json_encode([
        "status" => "success", 
        "message" => "User created successfully",
        "uid" => $uid,
        "name" => $name,
        "balance" => $initial_balance
    ]);
} else {
    echo json_encode(["status" => "error", "message" => "Database error: " . $stmt->error]);
}
$stmt->close();
$conn->close();
?>