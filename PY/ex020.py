values = [i ** 2 for i in range (0,20,2)]
print (values)
print ("\n")
values2 = []
for i in range(0,20,2):
    values2.append(i*i)
print (values2)

array = ["사과", "자두", "바나나", "초콜릿", "파인애플"]

output = [fruit for fruit in array if fruit != "초콜릿"]

print (output)