import tkinter as tk
from datetime import datetime
import csv
import serial

PORT = "COM3"
BAUD = 9600

ser = serial.Serial(PORT, BAUD, timeout=1)

attendance = {}

root = tk.Tk()
root.title("RFID Attendance System")
root.geometry("700x450")
root.configure(bg="black")

title = tk.Label(root, text="RFID Attendance System", fg="cyan", bg="black", font=("Helvetica", 18, "bold"))
title.pack(pady=10)

text = tk.Text(root, height=20, width=80, bg="black", fg="white", font=("Courier", 11))
text.pack(padx=10, pady=10)

def save_attendance(name, status, now):
    with open("attendance.csv", "a", newline="") as file:
        writer = csv.writer(file)
        writer.writerow([name, status, now])

def process_scan(data):
    now = datetime.now().strftime("%Y-%m-%d %H:%M:%S")

    if " - " not in data:
        return

    name, action = data.split(" - ", 1)

    if name == "Invalid":
        line = f"[{now}] Invalid Card\n"
        text.insert(tk.END, line)
        text.see(tk.END)
        return

    if action == "Scan":
        if name in attendance:
            status = "Already Marked"
            line = f"[{now}] {name} - {status}\n"
        else:
            attendance[name] = True
            status = "Present"
            save_attendance(name, status, now)
            line = f"[{now}] {name} - {status}\n"

        text.insert(tk.END, line)
        text.see(tk.END)

    elif action == "Repeat":
        line = f"[{now}] {name} - Already Marked\n"
        text.insert(tk.END, line)
        text.see(tk.END)

def listen_serial():
    if ser.in_waiting:
        data = ser.readline().decode(errors="ignore").strip()
        if data:
            print(data)
            process_scan(data)

    root.after(100, listen_serial)

listen_serial()
root.mainloop()
