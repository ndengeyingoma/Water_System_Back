<!DOCTYPE html>
<html>
<head>
    <title>Water Prepaid System - Admin Dashboard</title>
    <meta charset="UTF-8">
    <style>
        * { box-sizing: border-box; }
        body { font-family: 'Segoe UI', Arial, sans-serif; margin: 0; padding: 20px; background: #f0f7ff; }
        .container { max-width: 1400px; margin: 0 auto; }
        h1 { color: #1a5276; margin-bottom: 20px; }
        .stats { display: grid; grid-template-columns: repeat(4, 1fr); gap: 20px; margin-bottom: 30px; }
        .stat-card { background: white; padding: 20px; border-radius: 15px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); text-align: center; }
        .stat-card h3 { color: #666; font-size: 14px; margin: 0 0 10px 0; }
        .stat-card .value { font-size: 32px; font-weight: bold; color: #1a5276; }
        .card { background: white; border-radius: 15px; padding: 20px; margin-bottom: 30px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }
        .card h2 { color: #1a5276; margin: 0 0 15px 0; border-bottom: 2px solid #3498db; padding-bottom: 10px; }
        .card h3 { color: #1a5276; margin: 15px 0 10px 0; }
        table { width: 100%; border-collapse: collapse; }
        th, td { padding: 12px; text-align: left; border-bottom: 1px solid #ddd; }
        th { background: #3498db; color: white; }
        tr:hover { background: #f5f5f5; }
        .low-balance { color: #e74c3c; font-weight: bold; }
        .refresh-btn { background: #3498db; color: white; border: none; padding: 10px 20px; border-radius: 5px; cursor: pointer; margin-bottom: 20px; font-size: 16px; }
        .refresh-btn:hover { background: #2980b9; }
        .error-box { background: #ffe0e0; color: #c0392b; padding: 15px; border-radius: 10px; margin: 20px 0; display: none; }
        .success-box { background: #d4edda; color: #155724; padding: 15px; border-radius: 10px; margin: 20px 0; display: none; }
        .add-credit-form, .add-user-form { display: flex; gap: 10px; margin-top: 15px; flex-wrap: wrap; align-items: center; }
        .add-credit-form select, .add-credit-form input, .add-user-form input { padding: 8px 12px; border: 1px solid #ddd; border-radius: 5px; font-size: 14px; }
        .add-credit-form button, .add-user-form button { background: #27ae60; color: white; border: none; padding: 8px 20px; border-radius: 5px; cursor: pointer; }
        .add-credit-form button:hover, .add-user-form button:hover { background: #219a52; }
        hr { margin: 20px 0; }
    </style>
</head>
<body>
    <div class="container">
        <h1>💧 Water Prepaid System Admin Dashboard</h1>
        
        <button class="refresh-btn" onclick="loadDashboardData()">🔄 Refresh Data</button>
        
        <!-- Stats Cards -->
        <div class="stats">
            <div class="stat-card"><h3>Total Users</h3><div class="value" id="total_users">--</div></div>
            <div class="stat-card"><h3>Total Water Sold</h3><div class="value" id="total_water">--</div><small>Liters</small></div>
            <div class="stat-card"><h3>Total Revenue</h3><div class="value" id="total_revenue">--</div><small>RWF</small></div>
            <div class="stat-card"><h3>Price per Liter</h3><div class="value" id="price_per_liter">--</div><small>RWF</small></div>
        </div>
        
        <!-- Error/Success Messages -->
        <div id="errorBox" class="error-box"></div>
        <div id="successBox" class="success-box"></div>
        
        <!-- ADD NEW USER SECTION -->
        <div class="card">
            <h2>➕ Add New User</h2>
            <div class="add-user-form">
                <input type="text" id="newUserUID" placeholder="Card UID (e.g., D5EB0807)" style="width: 200px;">
                <input type="text" id="newUserName" placeholder="Full Name" style="width: 200px;">
                <input type="number" id="newUserBalance" placeholder="Initial Balance (RWF)" value="2000" style="width: 150px;">
                <button onclick="addNewUser()">Add User</button>
            </div>
            <div id="addUserMessage" style="margin-top: 10px;"></div>
        </div>
        
        <!-- ADD CREDIT SECTION -->
        <div class="card">
            <h2>➕ Add Credit to Existing User</h2>
            <div class="add-credit-form">
                <select id="userSelect" style="width: 250px;">
                    <option value="">-- Select User --</option>
                </select>
                <input type="number" id="creditAmount" placeholder="Amount (RWF)" step="100">
                <button onclick="addCredit()">Add Credit</button>
            </div>
        </div>
        
        <!-- Users Table -->
        <div class="card">
            <h2>👥 Registered Users</h2>
            <div style="overflow-x: auto;">
                <table id="usersTable">
                    <thead>
                        <tr><th>UID</th><th>Name</th><th>Balance (RWF)</th><th>Total Used (L)</th><th>Status</th></thead>
                    </thead>
                    <tbody id="usersTableBody">
                        <tr><td colspan="5" style="text-align: center;">Loading...</td></tr>
                    </tbody>
                </table>
            </div>
        </div>
        
        <!-- Transactions Table -->
        <div class="card">
            <h2>📋 Recent Transactions</h2>
            <div style="overflow-x: auto;">
                <table id="transactionsTable">
                    <thead>
                        <tr><th>UID</th><th>Liters</th><th>Cost (RWF)</th><th>Balance After</th><th>Date/Time</th></tr>
                    </thead>
                    <tbody id="transactionsTableBody">
                        <tr><td colspan="5" style="text-align: center;">Loading...</td></tr>
                    </tbody>
                </table>
            </div>
        </div>
    </div>
    
    <script>
        function loadDashboardData() {
            console.log("Loading dashboard data...");
            
            fetch('get-stats.php')
                .then(function(response) {
                    if (!response.ok) {
                        throw new Error("HTTP " + response.status);
                    }
                    return response.json();
                })
                .then(function(data) {
                    console.log("Data received:", data);
                    
                    if (data.status === "success") {
                        // Safe number conversion
                        var totalUsers = Number(data.total_users) || 0;
                        var totalWater = Number(data.total_water) || 0;
                        var totalRevenue = Number(data.total_revenue) || 0;
                        var pricePerLiter = Number(data.price_per_liter) || 1;
                        
                        // Update stats
                        document.getElementById('total_users').innerText = totalUsers;
                        document.getElementById('total_water').innerText = totalWater.toFixed(2);
                        document.getElementById('total_revenue').innerText = totalRevenue.toFixed(2);
                        document.getElementById('price_per_liter').innerText = pricePerLiter;
                        
                        // Update user dropdown
                        var userSelect = document.getElementById('userSelect');
                        userSelect.innerHTML = '<option value="">-- Select User --</option>';
                        
                        // Update users table
                        var usersHtml = '';
                        if (data.users && data.users.length > 0) {
                            for (var i = 0; i < data.users.length; i++) {
                                var u = data.users[i];
                                var balance = Number(u.balance) || 0;
                                var totalUsed = Number(u.total_water_used) || 0;
                                var balanceClass = (balance < 500) ? 'low-balance' : '';
                                
                                usersHtml += '<tr>';
                                usersHtml += '<td>' + escapeHtml(u.uid) + '</td>';
                                usersHtml += '<td>' + escapeHtml(u.name) + '</td>';
                                usersHtml += '<td class="' + balanceClass + '">' + balance.toFixed(2) + '</td>';
                                usersHtml += '<td>' + totalUsed.toFixed(2) + '</td>';
                                usersHtml += '<td>' + (u.is_active ? '✅ Active' : '❌ Inactive') + '</td>';
                                usersHtml += '</tr>';
                                
                                userSelect.innerHTML += '<option value="' + escapeHtml(u.uid) + '">' + escapeHtml(u.name) + ' (' + u.uid + ')</option>';
                            }
                        } else {
                            usersHtml = '<tr><td colspan="5" style="text-align: center;">No users registered</td></tr>';
                        }
                        document.getElementById('usersTableBody').innerHTML = usersHtml;
                        
                        // Update transactions table
                        var transactionsHtml = '';
                        if (data.transactions && data.transactions.length > 0) {
                            for (var i = 0; i < data.transactions.length; i++) {
                                var t = data.transactions[i];
                                var liters = Number(t.liters) || 0;
                                var cost = Number(t.cost) || 0;
                                var balanceAfter = Number(t.balance_after) || 0;
                                
                                transactionsHtml += '<tr>';
                                transactionsHtml += '<td>' + escapeHtml(t.uid) + '</td>';
                                transactionsHtml += '<td>' + liters.toFixed(2) + '</td>';
                                transactionsHtml += '<td>' + cost.toFixed(2) + '</td>';
                                transactionsHtml += '<td>' + balanceAfter.toFixed(2) + '</td>';
                                transactionsHtml += '<td>' + (t.timestamp || 'N/A') + '</td>';
                                transactionsHtml += '</tr>';
                            }
                        } else {
                            transactionsHtml = '<tr><td colspan="5" style="text-align: center;">No transactions yet</td></tr>';
                        }
                        document.getElementById('transactionsTableBody').innerHTML = transactionsHtml;
                        
                        document.getElementById('errorBox').style.display = 'none';
                    } else {
                        showError(data.message || 'Unknown error');
                    }
                })
                .catch(function(error) {
                    console.error("Fetch error:", error);
                    showError('Connection failed: ' + error.message);
                });
        }
        
        // ==================== ADD NEW USER ====================
        function addNewUser() {
            var uid = document.getElementById('newUserUID').value.trim();
            var name = document.getElementById('newUserName').value.trim();
            var balance = document.getElementById('newUserBalance').value;
            
            if (!uid) {
                showError('Please enter Card UID');
                return;
            }
            if (!name) {
                showError('Please enter User Name');
                return;
            }
            if (!balance || balance < 0) {
                showError('Please enter valid initial balance');
                return;
            }
            
            fetch('create-user.php', {
                method: 'POST',
                headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
                body: 'uid=' + encodeURIComponent(uid) + 
                      '&name=' + encodeURIComponent(name) + 
                      '&balance=' + encodeURIComponent(balance)
            })
            .then(function(response) { return response.json(); })
            .then(function(data) {
                if (data.status === 'success') {
                    document.getElementById('addUserMessage').innerHTML = '<span style="color:green;">✅ User created successfully!</span>';
                    document.getElementById('newUserUID').value = '';
                    document.getElementById('newUserName').value = '';
                    document.getElementById('newUserBalance').value = '2000';
                    loadDashboardData(); // Refresh the table
                    setTimeout(function() {
                        document.getElementById('addUserMessage').innerHTML = '';
                    }, 3000);
                } else {
                    document.getElementById('addUserMessage').innerHTML = '<span style="color:red;">❌ ' + data.message + '</span>';
                }
            })
            .catch(function(error) {
                document.getElementById('addUserMessage').innerHTML = '<span style="color:red;">Error: ' + error.message + '</span>';
            });
        }
        
        // ==================== ADD CREDIT ====================
        function addCredit() {
            var uid = document.getElementById('userSelect').value;
            var amount = document.getElementById('creditAmount').value;
            
            if (!uid) {
                showError('Please select a user');
                return;
            }
            if (!amount || amount <= 0) {
                showError('Please enter a valid amount');
                return;
            }
            
            fetch('add-credit.php', {
                method: 'POST',
                headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
                body: 'uid=' + encodeURIComponent(uid) + '&amount=' + encodeURIComponent(amount)
            })
            .then(function(r) { return r.json(); })
            .then(function(data) {
                if (data.status === 'success') {
                    showSuccess('✅ Credit added! New balance: ' + data.new_balance + ' RWF');
                    loadDashboardData();
                    document.getElementById('creditAmount').value = '';
                    setTimeout(function() {
                        document.getElementById('successBox').style.display = 'none';
                    }, 3000);
                } else {
                    showError(data.message || 'Failed to add credit');
                }
            })
            .catch(function(error) {
                showError('Error adding credit: ' + error.message);
            });
        }
        
        function showError(msg) {
            var errorBox = document.getElementById('errorBox');
            errorBox.innerHTML = '❌ ' + msg;
            errorBox.style.display = 'block';
            setTimeout(function() {
                errorBox.style.display = 'none';
            }, 5000);
        }
        
        function showSuccess(msg) {
            var successBox = document.getElementById('successBox');
            successBox.innerHTML = msg;
            successBox.style.display = 'block';
        }
        
        function escapeHtml(str) {
            if (!str) return '';
            return str.replace(/[&<>]/g, function(m) {
                if (m === '&') return '&amp;';
                if (m === '<') return '&lt;';
                if (m === '>') return '&gt;';
                return m;
            });
        }
        
        // Load data when page opens
        loadDashboardData();
        
        // Auto-refresh every 30 seconds
        setInterval(loadDashboardData, 30000);
    </script>
</body>
</html>