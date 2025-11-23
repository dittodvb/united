import serial
import matplotlib.pyplot as plt
import matplotlib
import threading
import time
from multiprocessing import Process,Pipe,Value,Array
import tkinter as tk
from tkinter.scrolledtext import ScrolledText
from datetime import datetime
import os
import pandas as pd
import csv
from decimal import *
from decimal import Decimal
import ctypes
import ctypes.wintypes
import winsound
import copy
matplotlib.use('TkAgg')

# Constants
CHARLEN = 128

# Global Variables
com_num = 3
com_num2 = 4
flag_open = False
flag_ready = False
flag_auto = False
flag_ad = 0
ss_receive = ""
ss_send = ""
m_edit_delay = 00

voltage_max=5
cycle=10
limit=5

if limit!=0:
    size=int(limit*1250/cycle)
else:
    size=int(320000/cycle)

size=624
displacement_count=21
#k=0

#size=50000

y_min=0
y_max=voltage_max

def read_GMR1(i,j,GMR1,str1,str2,str3):
    data=voltage_max*(16*(16*int(str1,16)+int(str2,16))+int(str3,16))/(2**12)
    GMR1[size*j+i]=data
    #print(f"GMR1---{data:.3}")
    
def read_GMR2(i,j,GMR2,str1,str2,str3):
    data=voltage_max*(16*(16*int(str1,16)+int(str2,16))+int(str3,16))/(2**12)
    GMR2[size*j+i]=data
    #print(f"GMR2---{data:.3}")

def read_GMR3(i,j,GMR3,str1,str2,str3):
    data=voltage_max*(16*(16*int(str1,16)+int(str2,16))+int(str3,16))/(2**12)
    GMR3[size*j+i]=data
    #print(f"GMR3---{data:.3}")

def read_GMR4(i,j,GMR4,str1,str2,str3):
    data=voltage_max*(16*(16*int(str1,16)+int(str2,16))+int(str3,16))/(2**12)
    GMR4[size*j+i]=data
    #print(f"GMR4---{data:.3}")

def read_GMR5(i,j,GMR5,str1,str2,str3):
    data=voltage_max*(16*(16*int(str1,16)+int(str2,16))+int(str3,16))/(2**12)
    GMR5[size*j+i]=data
    #print(f"GMR5---{data:.3}")

def read_GMR6(i,j,GMR6,str1,str2,str3):
    data=voltage_max*(16*(16*int(str1,16)+int(str2,16))+int(str3,16))/(2**12)
    GMR6[size*j+i]=data
    #print(f"GMR6---{data:.3}")

def read_GMR7(i,j,GMR7,str1,str2,str3):
    data=voltage_max*(16*(16*int(str1,16)+int(str2,16))+int(str3,16))/(2**12)
    GMR7[size*j+i]=data
    #print(f"GMR7---{data:.3}")

def read_inductor(i,j,Inductor,str1,str2,str3):
    data=voltage_max*(16*(16*int(str1,16)+int(str2,16))+int(str3,16))/(2**12)
    Inductor[size*j+i]=data
    #print(f"inductor---{data:.3}")

def division(i,j,string,Inductor,GMR1,GMR2,GMR3,GMR4,GMR5,GMR6,GMR7):
    string=string.hex()
    #print(string)

    read_inductor(i,j,Inductor,string[0],string[1],string[2])
    read_GMR1(i,j,GMR1,string[4],string[5],string[6])
    read_GMR2(i,j,GMR2,string[12],string[13],string[14])
    read_GMR3(i,j,GMR3,string[20],string[21],string[22])
    read_GMR4(i,j,GMR4,string[28],string[29],string[30])
    read_GMR5(i,j,GMR5,string[36],string[37],string[38])
    read_GMR6(i,j,GMR6,string[44],string[45],string[46])
    read_GMR7(i,j,GMR7,string[52],string[53],string[54])

def check_connection(port,baud_rate,timeout,write_timeout):
    while True:
        try:
            sensor=serial.Serial(port,baud_rate,timeout=timeout,write_timeout=write_timeout)
            if sensor.is_open:
                return sensor
        except serial.SerialException as e:
            print(f"Serial connection error:{e}")
            time.sleep(1)

def monitor_and_reconnect(sensor,port,baud_rate,timeout,write_timeout):
    while True:
        if sensor and sensor.is_open:
            print("Connection is active.")
            return
        else:
            print("Connection lost.")
            sensor=check_connection(port,baud_rate,timeout,write_timeout)
            print("Reconnected successfully.")

def initial_connection(port,baud_rate,timeout,write_timeout):
    while True:
        sensor=check_connection(port,baud_rate,timeout,write_timeout)
        print("Clear initial connection.")
        if sensor:
            return sensor
        time.sleep(1)

def serial_write(sensor,buf_send,port,baud_rate,timeout,write_timeout):
    while True:
        try:
            print("Attempting to send data.")
            bytes_written=sensor.write(buf_send)
            sensor.flush()
            print(f"Sent {bytes_written} bytes.")
            return sensor

        except serial.SerialTimeoutException:
            print("Write operation timed out. Disconnecting and retrying...")
            sensor.close()
            sensor=check_connection(port,baud_rate,timeout,write_timeout)

        except serial.SerialException as e:
            print(f"Serial communication error:{e}")
        
        print("Retrying.")
        time.sleep(1)

def measure(connect,start,Inductor,GMR1,GMR2,GMR3,GMR4,GMR5,GMR6,GMR7,disp,device):
    port=device
    baud_rate=115200
    timeout=1000
    write_timeout=3
    sensor=initial_connection(port,baud_rate,timeout,write_timeout)
    
    #sensor=serial.Serial('COM4',115200,timeout=3)

    buf_send=bytearray(5)
    buf_send[0]=66
    buf_send[1]=0
    buf_send[2]=cycle
    buf_send[3]=0
    buf_send[4]=limit

    while True:
        if connect.poll():
            #print("Start")
            break

    monitor_and_reconnect(sensor,port,baud_rate,timeout,write_timeout)
    if not sensor.is_open:
        print("Error:Serial port is not open.")

    for j in range(displacement_count):
        #sensor.write(buf_send)
        if j==0:
            serial_write(sensor,buf_send,port,baud_rate,timeout,write_timeout)
            #print("Start.")
        else:
            sensor.write(buf_send)

        for i in range(size):
            #print(f"i={i}")
            #now=time.time()
            string=sensor.read(32)
            #print(string)
            connect.send(size*j+i)
            if len(string)==0:
                print(f"i={i}:There is no received signal.")
                break
            division(i,j,string,Inductor,GMR1,GMR2,GMR3,GMR4,GMR5,GMR6,GMR7)
            #t[i]=now-start.value
            disp[size*j+i]=j/10
        time.sleep(2)
    connect.send(size)
    connect.close()
    sensor.close()

def gui(conn,k,grid):
    
    root=tk.Tk()
    root.title("Sigma Control")
    root.geometry("800x500")

    def on_close():
        root.quit()
        root.destroy()

    root.protocol("WM_DELETE_WINDOW",on_close)

    # Function Definitions
    def on_button_connect():
        global flag_open
        global ser
        try:
            ser = serial.Serial(port=f'COM{com_num}', baudrate=9600, timeout=1)
            flag_open = True
            m_info.config(text="Connected")
            print("Connected")

            # Example of sending a command and receiving a response
            send_recv("Q:\r\n")
            send_recv(":MEASure:ITEM 53, 18\r\n")
            send_recv(":MEASure?\r\n")

        except serial.SerialException as e:
            m_info.config(text=f"Connection failed: {e}")
            print(f"Connection failed: {e}")

    def on_button_close():
        global flag_open
        if flag_open:
            ser.close()
            flag_open = False
            m_info.config(text="Closed connection")

    def on_button_read_file():
        global ss_send
        try:
            with open("-1mm.txt", "r") as file:
                ss_send = file.read().replace('\n', '\r\n')
            m_edit_send.delete('1.0', tk.END)
            m_edit_send.insert(tk.END, ss_send)
            m_info.config(text="File read successfully")
            print("File read successfully")
        except FileNotFoundError:
            m_info.config(text="File not found")
            print("File not found")

    def on_button_send():
        send_one_line()

    def on_button_send_clear():
        global ss_send
        ss_send = ""
        m_edit_send.delete('1.0', tk.END)
        m_info.config(text="Send data cleared")

    def on_button_recv_clear():
        global ss_receive
        ss_receive = ""
        m_edit_receive.delete('1.0', tk.END)
        m_info.config(text="Receive data cleared")

    def on_button_send_add(new_addition):
        global ss_send
        
        if len(new_addition)==0:
            additional_data = m_edit_send_add.get()
        else:
            additional_data=new_addition
        
        #additional_data = m_edit_send_add.get()
        if additional_data:
            ss_send = additional_data + "\r\n" + ss_send
            m_edit_send.delete('1.0', tk.END)
            m_edit_send.insert(tk.END, ss_send)
            m_info.config(text="Data added")
            print(f"Data add:{additional_data}")
        else:
            m_info.config(text="No data to add")
            print("No data to add")

    def on_button_stop():
        send_recv("L:E\r\n")
        m_info.config(text="Stopped")

    def on_button_send_del():
        global ss_send
        lines = ss_send.split('\r\n')
        if lines:
            lines.pop(0)
            ss_send = '\r\n'.join(lines)
            m_edit_send.delete('1.0', tk.END)
            m_edit_send.insert(tk.END, ss_send)
            m_info.config(text="First line deleted")

    def on_button_start():
        #print(f"k={k}")

        on_button_connect()
        #print("Connected.")
        time.sleep(1)
        on_button_read_file()
        #print("Read file.")
        time.sleep(1)
        for i in range(7):
            send_one_line()
            print("Send one line.")
            
            if i==3:
                print("Release 300 sec.")
                for i in range(30):
                    time.sleep(10)
                    print(f"{(i+1)*10} sec...")
                
                if k!=0:
                    if k%grid!=0:
                        on_button_send_add("S:21")
                        send_one_line()
                        time.sleep(2)
                        on_button_send_add("D:2S1000F1000R1000")
                        send_one_line()
                        time.sleep(2)
                        on_button_send_add("M:2-P750")
                        send_one_line()
                        time.sleep(2)
                        on_button_send_add("G:")
                        send_one_line()
                        time.sleep(2)
                    else:
                        on_button_send_add("S:31")
                        send_one_line()
                        time.sleep(2)
                        on_button_send_add("D:3S1000F1000R1000")
                        send_one_line()
                        time.sleep(2)
                        on_button_send_add("M:3-P750")
                        send_one_line()
                        time.sleep(2)
                        on_button_send_add("G:")
                        send_one_line()
                        time.sleep(2)
                        on_button_send_add("S:21")
                        send_one_line()
                        time.sleep(2)
                        on_button_send_add("D:2S1000F1000R1000")
                        send_one_line()
                        time.sleep(2)
                        on_button_send_add("A:2+P0")
                        send_one_line()
                        time.sleep(2)
                        on_button_send_add("G:")
                        send_one_line()
                        time.sleep(2)
            time.sleep(1)
        #time.sleep(k+1)

        print("Send start signal.")
        conn.send(1)
        #k+=1
        #print(f"k={k}")
        n=0
        
        while True:
            n=conn.recv()
            #print(f"n={n}")
            if n%size==size-1 and n!=0:
                time.sleep(1)
                print(f"n={n}---Push 0.1mm.")
                send_one_line()
                send_one_line()
                #time.sleep(1)

            if not conn.poll(3):
                print(f"No signal for {3} sec.")
                send_one_line()
                send_one_line()
                #winsound.Beep(1000,300)
                on_close()
                break

    def send_one_line():
        global ss_send, ss_receive, flag_ad
        if not flag_open:
            m_info.config(text="Not connected")
            print("Not Connected")
            return

        if not ss_send:
            m_info.config(text="No data to send")
            print("No data to send")
            return

        lines = ss_send.split('\r\n')
        if lines:
            line = lines.pop(0)
            ss_send = '\r\n'.join(lines)
            m_edit_send.delete('1.0', tk.END)
            m_edit_send.insert(tk.END, ss_send)

            if line:
                response = send_recv(line + "\r\n")
                '''
                if line.startswith("G"):
                    time.sleep(int(delay_entry.get()) / 1000.0)
                '''

                if line.startswith("M"):
                    flag_ad = 1
                elif line.startswith("G") and flag_ad == 1:
                    flag_ad = 2
                elif line.startswith("Q") and flag_ad == 2:
                    send_recv(":MEASure?\r\n")
                    flag_ad = 0

                ss_receive += f"Sent: {line}\nReceived: {response}\n"
                m_edit_receive.insert(tk.END, f"Sent: {line}\nReceived: {response}\n")
                m_edit_receive.yview(tk.END)  # Scroll to the end

    def send_recv(command):
        ser.write(command.encode())
        #time.sleep(1)  # Wait for the response
        response = ser.read(CHARLEN).decode()
        return response

    frame_upper=tk.Frame(root,pady=5,padx=20,bd=1,height=400)
    frame_upper.pack(side=tk.LEFT)
    frame_lower=tk.Frame(root,pady=5,padx=20,bd=1,height=400)
    frame_lower.pack(side=tk.LEFT)

    # Info Label
    m_info = tk.Label(frame_upper, text="Info")
    m_info.pack(pady=5)

    # Entry for Send Add
    m_edit_send_add = tk.Entry(frame_upper)
    m_edit_send_add.pack(pady=5)

    # Label for Send Text
    send_label = tk.Label(frame_upper,text="送信データ")
    send_label.pack(pady=5)

    # Text widget for Send
    m_edit_send = ScrolledText(frame_upper,height=10)
    m_edit_send.pack(pady=5)

    # Label for Receive Text
    receive_label = tk.Label(frame_upper,text="受信データ")
    receive_label.pack(pady=5)

    # Text widget for Receive
    m_edit_receive = ScrolledText(frame_upper,height=10)
    m_edit_receive.pack(pady=5)

    # Label and Entry for Delay
    delay_label = tk.Label(frame_upper,text="Delay (ms):")
    delay_label.pack(pady=5)
    delay_entry = tk.Entry(frame_upper,textvariable=tk.IntVar(value=m_edit_delay))
    delay_entry.pack(pady=5)
    
    button_connect=tk.Button(frame_lower,text="Connect",command=on_button_connect)
    button_connect.pack(pady=5)
    button_RF=tk.Button(frame_lower,text="Read File",command=on_button_read_file)
    button_RF.pack(pady=5)
    button_send=tk.Button(frame_lower,text="Send",command=on_button_send)
    button_send.pack(pady=5)
    button_start=tk.Button(frame_lower,text="Start",command=on_button_start)
    button_start.pack(pady=5)
    button_close=tk.Button(frame_lower,text="Close", command=on_button_close)
    button_close.pack(pady=5)
    button_SC=tk.Button(frame_lower,text="Send Clear",command=on_button_send_clear)
    button_SC.pack(pady=5)
    button_RC=tk.Button(frame_lower,text="Receive Clear",command=on_button_recv_clear)
    button_RC.pack(pady=5)
    button_SA=tk.Button(frame_lower,text="Send Add",command=on_button_send_add)
    button_SA.pack(pady=5)
    button_stop=tk.Button(frame_lower,text="Stop",command=on_button_stop)
    button_stop.pack(pady=5)
    button_SD=tk.Button(frame_lower,text="Send Delete",command=on_button_send_del)
    button_SD.pack(pady=5)

    #root.after(1000,on_button_start()) #Comment out:display GUI window

    root.mainloop()

if __name__=="__main__":
    d=datetime.now().date().strftime("%m%d")
    variable=[]
    #sensor=serial.Serial('COM4',115200,timeout=3)

    device=input("Input device name:")
    #sensor_number=10
    '''
    area=input("Input area label:")
    area=int(area)
    '''

    grid=int(input("Input one side grid count:"))
    epoch=grid**2

    y_initial=int(input("Input y_initial:"))

    for i in range(epoch+1):
        variable.append([])
    
    for i in range(epoch):
        k=i
        j=0

        x=(k%(grid))*3
        y=(k//(grid))*3+y_initial
        print(f"k={k}:(x,y)=({x},{y})")

        if y>15:
            break
        
        #label=f"{sensor_number}-{i+1}"
        #label=f"{area}-{i+1}"
        label=f"({x},{y})-{j+1}"
        #print(label)

        #file=f"{d}-S{label}.csv"
        #file=f"{d}-A{label}.csv"
        file=f"{label}-{d}"
        #file=f"A{label}.csv"
        search=os.path.isfile(f"{file}.csv")

        while search==True:
            j+=1
            #label=f"{sensor_number}-{i+1}"
            #label=f"{area}-{i+1}"
            label=f"({x},{y})-{j+1}"
            #print(label)
            #file=f"{d}-S{label}.csv"
            #file=f"{d}-A{label}.csv"
            #file=f"A{label}.csv"
            file=f"{label}-{d}"
            search=os.path.isfile(f"{file}.csv")

        #print(f"S{label}")
        #print(f"A{label}")
        print(label)

        send,recv=Pipe()
        start=Value('d',0)
        #t=Array('d',size)
        Inductor=Array('d',displacement_count*size)
        GMR1=Array('d',displacement_count*size)
        GMR2=Array('d',displacement_count*size)
        GMR3=Array('d',displacement_count*size)
        GMR4=Array('d',displacement_count*size)
        GMR5=Array('d',displacement_count*size)
        GMR6=Array('d',displacement_count*size)
        GMR7=Array('d',displacement_count*size)
        disp=Array('d',displacement_count*size)

        p1=Process(target=measure,args=(send,start,Inductor,GMR1,GMR2,GMR3,GMR4,GMR5,GMR6,GMR7,disp,device,))
        p2=Process(target=gui,args=(recv,k,grid,))

        p1.start()
        p2.start()

        p1.join()
        print("end measuring.")
        end=time.time()
        time_average=(end-start.value)/size
        #print(f"passed time:{end-start.value:.4}---average:{Decimal(time_average):.4}")
        
        p2.join()
        #sensor.close()

        '''
        t=[]
        for i in range(21*size):
            t.append(time_average*(i+1))
        '''

        y=list(disp)
        #t=list(t)
        data=[list(Inductor),list(GMR1),list(GMR2),list(GMR3),list(GMR4),list(GMR5),list(GMR6),list(GMR7)]

        #plt.title(f"Sensor {label}")
        plt.title(f"{label}")
        plt.plot(y,data[0],label="Inductor")
        plt.plot(y,data[1],label="GMR1")
        plt.plot(y,data[2],label="GMR2")
        plt.plot(y,data[3],label="GMR3")
        plt.plot(y,data[4],label="GMR4")
        plt.plot(y,data[5],label="GMR5")
        plt.plot(y,data[6],label="GMR6")
        plt.plot(y,data[7],label="GMR7")
        plt.xlabel("Displacement[mm]")
        plt.ylabel("Voltage[V]")
        #plt.ylim(y_min,y_max)
        plt.legend(loc="upper left",bbox_to_anchor=(1, 1),framealpha=1)
        plt.tight_layout()
        '''
        plt.savefig(f"{d}-S{label}.png")
        print(f"Save image file:{d}-S{label}.png")
        '''
        plt.savefig(f"{file}.png")
        print(f"Save image file:{file}.png")
        
        #plt.show()

        l=[]
        for i in range(displacement_count*size):
            l.append([i,data[0][i],data[1][i],data[2][i],data[3][i],data[4][i],data[5][i],data[6][i],data[7][i],y[i]])

        if search==False:
            print(f"Make new csv file ({file}.csv).")
            header=["n","Inductor","GMR1","GMR2","GMR3","GMR4","GMR5","GMR6","GMR7","y"]
            with open(f"{file}.csv","w",newline="") as f:
                writer=csv.writer(f)
                writer.writerow(header)
                writer.writerows(l)

        else:
            print(f"Add data.---{file}.csv")
            df=pd.read_csv(f"{file}.csv")
            addition=pd.DataFrame(l)
            addition.to_csv(f"{file}.csv",index=False,mode='a',header=False)

        y.clear()
        l.clear()
        data.clear()
        
        plt.close()

    winsound.Beep(1000,300)
    print("Finish.")