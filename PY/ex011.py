dictionay:dict = {
    'name' : '7D 건조 망고',
    'type' : '당절임',
    'ingredient' : ["망고", "설탕", "메타중아황산나트륨","치자황색소"],
    'origin' : '필리핀'
}

for k in dictionay:
    print (k)


for key in dictionay:
    print(dictionay[key])
    
dictionay['origin'] = '태국'

print(dictionay)