<?php
header('Content-Type: application/json');
include 'config.php';

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $uid = $_POST['uid'] ?? '';
    $liters = floatval($_POST['liters'] ?? 0);
    $cost = floatval($_POST['cost'] ?? 0);
    $balance_after = floatval($_POST['balance_after'] ?? 0);
    $device_id = $_POST['device_id'] ?? 'ESP32_001';
    
    if (empty($uid)) {
        echo json_encode(["status" => "error", "message" => "UID required"]);
        exit;
    }
    
    // Insert transaction
    $sql = "INSERT INTO transactions (uid, liters, cost, balance_after, device_id) 
            VALUES (?, ?, ?, ?, ?)";
    $stmt = $conn->prepare($sql);
    $stmt->bind_param("sddds", $uid, $liters, $cost, $balance_after, $device_id);
    
    if ($stmt->execute()) {
        // Update user balance
        $update_sql = "UPDATE users SET balance = ?, last_active = NOW() WHERE uid = ?";
        $update_stmt = $conn->prepare($update_sql);
        $update_stmt->bind_param("ds", $balance_after, $uid);
        $update_stmt->execute();
        
        echo json_encode(["status" => "success", "message" => "Transaction saved"]);
    } else {
        echo json_encode(["status" => "error", "message" => $stmt->error]);
    }
    $stmt->close();
} else {
    echo json_encode(["status" => "error", "message" => "POST method required"]);
}
$conn->close();
?>