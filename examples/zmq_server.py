import zmq

def start_server():
    context = zmq.Context()
    socket = context.socket(zmq.REP)
    socket.bind("tcp://*:5556") 

    file_name = "received_packets.txt"
    count = 0

    print("--- ZMQ SERVER STARTED (Waiting for Android) ---")

    while True:
        message = socket.recv_string()
        count += 1
        
        with open(file_name, "a", encoding="utf-8") as f:
            f.write(f"Packet {count}: {message}\n")
        
        print(f"\n[RECEIVED] Получено пакетов: {count}")
        print("--- Содержимое файла лога ---")
        with open(file_name, "r", encoding="utf-8") as f:
            print(f.read())
        print("-----------------------------")

        socket.send_string("Hello from Server!")

if __name__ == "__main__":
    start_server()