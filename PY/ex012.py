dict1:dict = {} #empty dict

dict1['제품명'] = '7D 건조망고'
# print (dict1)
dict1['종류'] = '당절임과육'
dict1['영양정보'] = ['망고', '설탕', '메타중아황산나트륨', '치자황색소', '망고과육2%']

# print (dict1)

serch_word = input("찾는게 있으신가요? : ")
# print(dict1[serch_word])
if dict1.get(serch_word) == None:
    print ("찾으시는 정보가 없습니다.")
else :
    print (dict1[serch_word])