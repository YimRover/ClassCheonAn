with open("Basic.txt", 'w',encoding = 'utf-8')as file_stream :
    file_stream.write("Hi\n")
    file_stream.write("메리크리스마스\n")
    file_stream.write("근데 여친이 없어\n")
    

with open("Basic.txt", 'r', encoding= 'utf-8') as fs : #한글을 입력하고, 읽을 때는 encoding = 'utf-8' 도 같이 넣어줘야 된다.
    # contents = fs.readline()
    # print(contents)
    # print(fs.readline())
    # print(fs.readline())
    for line in fs:
        print (line)