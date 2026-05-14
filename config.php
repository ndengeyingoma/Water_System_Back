<?php
$servername = "localhost";
$username = "root";
$password = "";
$dbname = "water_prepaid_system";

// Create connection
$conn = new mysqli($servername, $username, $password, $dbname);

// Check connection
if ($conn->connect_error) {
    die(json_encode(["status" => "error", "message" => "Connection failed: " . $conn->connect_error]));
}

// Set charset
$conn->set_charset("utf8");
?>