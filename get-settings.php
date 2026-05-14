
<?php
header('Content-type: application/json');
include'config.php';
$settings = [];
$sql = "SELECT setting_name, setting_value FROM settings";
$result = $conn->query($sql);

while ($row = $result->fetch_assoc()) {
    $settings[$row['setting_name']] = $row['setting_value'];
}

echo json_encode([
    "status" => "success",
    "data" => [
        "price_per_liter" => floatval($settings['price_per_liter'] ?? 1.0),
        "low_balance_threshold" => floatval($settings['low_balance_threshold
