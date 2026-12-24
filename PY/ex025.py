try:
    input_value = int(input("정수값 입력 :"))
except Exception as e:
    print ("문자를 입력하셨습니다.")
else :
    circum = 2* 3.14 * input_value
    area = 3.14 * input_value **2
    print (f"원주는 : {circum}")
    print (f"면적 : {area}")
finally:
    print ("계산이 끝나 종료합니다.")