character = {
    'name' : '기사',
    'level' : '12',
    'items' : {
        'sword' : '불꽃의 검',
        'armor' : '풀플레이트',
        'helmet' : '쇠사슬가면'
    },
    'skill' : ['베기', '펀치', '진심펀치', '진심베기', '아주진심을 담은 펀치', '진심을 담은 베기']
}

# enter_character = input("캐릭터 이름을 입력해주세요 : ")

# if character.get(enter_character) == None:
#     print("이름을 다시 입력해주세요.")
    
# else :
#     for key in character:
#         print(character[key])

# is -> 메모리 주소 같으냐, 다르냐
# isinstance(obj, type)


for items in character:
    if isinstance (character[items], list) :
        for item in character[items]:
            print (f'{items} : {item}')
    elif isinstance (character[items], dict) :
        for item in character[items]:
            print(f'{items} : {item}')
    else:
        print (f'{items} : {character[items]}')