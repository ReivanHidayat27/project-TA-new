from flask import Flask, render_template, request, redirect, url_for, session, jsonify
import sqlite3
from werkzeug.security import generate_password_hash, check_password_hash

app = Flask(__name__)
app.secret_key = 'kunci_rahasia_tabungan'

def get_db_connection():
    conn = sqlite3.connect('db_tabungan')
    conn.row_factory = sqlite3.Row
    return conn

@app.route('/')
def index():
    if 'user' in session:
        conn = get_db_connection()
        # Ambil data saldo terakhir [cite: 27]
        data = conn.execute('SELECT * FROM tabungan ORDER BY id DESC LIMIT 10').fetchall()
        saldo_sekarang = data[0]['total_saldo'] if data else 0
        conn.close()
        return render_template('dashboard.html', data=data, saldo=saldo_sekarang)
    return redirect(url_for('login'))

@app.route('/login', methods=['GET', 'POST'])
def login():
    if request.method == 'POST':
        username = request.form['username']
        password = request.form['password']
        # Logika verifikasi login sederhana
        if username == "admin" and password == "12345":
            session['user'] = username
            return redirect(url_for('index'))
    return render_template('login.html')

# API untuk ESP32 mengirim data 
@app.route('/update_saldo', methods=['POST'])
def update_saldo():
    content = request.json
    nominal = content.get('nominal')
    
    conn = get_db_connection()
    last_data = conn.execute('SELECT total_saldo FROM tabungan ORDER BY id DESC LIMIT 1').fetchone()
    current_total = (last_data['total_saldo'] if last_data else 0) + nominal
    
    conn.execute('INSERT INTO tabungan (nominal, total_saldo) VALUES (?, ?)', 
                 (nominal, current_total))
    conn.commit()
    conn.close()
    return jsonify({"status": "success", "total": current_total})

@app.route('/logout')
def logout():
    session.pop('user', None)
    return redirect(url_for('login'))

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)