<?php
header('Content-Type: application/json');
include 'config.php';

$uid = $_GET['uid'] ?? '';

if (empty($uid)) {
    echo json_encode(["status" => "error", "message" => "UID required"]);
    exit;
}

$sql = "SELECT uid, name, balance, is_active FROM users WHERE uid = ?";
$stmt = $conn->prepare($sql);
$stmt->bind_param("s", $uid);
$stmt->execute();
$result = $stmt->get_result();

if ($result->num_rows > 0) {
    $user = $result->fetch_assoc();
    echo json_encode(["status" => "success", "data" => $user]);
} else {
    echo json_encode(["status" => "error", "message" => "User not found"]);
}
$conn->close();
?>