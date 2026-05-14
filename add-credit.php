<?php
header('Content-Type: application/json');
include 'config.php';

$uid = $_POST['uid'] ?? '';
$amount = floatval($_POST['amount'] ?? 0);
$admin = $_POST['admin'] ?? 'system';

if (empty($uid) || $amount <= 0) {
    echo json_encode(["status" => "error", "message" => "Valid UID and amount required"]);
    exit;
}

// Get current balance
$sql = "SELECT balance FROM users WHERE uid = ?";
$stmt = $conn->prepare($sql);
$stmt->bind_param("s", $uid);
$stmt->execute();
$result = $stmt->get_result();

if ($result->num_rows > 0) {
    $user = $result->fetch_assoc();
    $new_balance = $user['balance'] + $amount;
    
    // Update balance
    $update_sql = "UPDATE users SET balance = ? WHERE uid = ?";
    $update_stmt = $conn->prepare($update_sql);
    $update_stmt->bind_param("ds", $new_balance, $uid);
    
    if ($update_stmt->execute()) {
        // Log credit transaction (optional)
        echo json_encode(["status" => "success", "new_balance" => $new_balance]);
    } else {
        echo json_encode(["status" => "error", "message" => "Update failed"]);
    }
} else {
    echo json_encode(["status" => "error", "message" => "User not found"]);
}
$conn->close();
?>