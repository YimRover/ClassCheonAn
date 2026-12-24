example_dictionary = {
    'KeyA' : 'value A',
    'KeyB' : 'value B',
    'KeyC' : 'value C',
}

print ("# 딕셔너리의 items() 함수")
print ("items() : ", example_dictionary.items())
print ("\n")

print ("# 딕셔너리의 items() 함수와 for 구문 조합")
for key, element in example_dictionary.items():
    print(f"{key} = {element}")