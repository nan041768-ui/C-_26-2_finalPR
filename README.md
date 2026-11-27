# C-_26-2_finalPR

### 문제: 이름 글자 수 동일·같은 날짜 입력 시 운세·행운 아이템 모두 동일 결과 출력
### 수정사항
- User 클래스: 생일 숫자 저장 변수 int birth 추가
- Cal 클래스 random_seed(): 시드 계산식 name.length() * date + birth 변경
- main(): 생일 입력 구문(cin >> user.birth) 추가
- prtResult(): 결과 리포트 생일 출력 항목 추가 (int 특성상 앞자리 0 생략 표시)