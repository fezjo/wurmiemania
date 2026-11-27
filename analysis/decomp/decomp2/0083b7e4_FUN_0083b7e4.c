// 0083b7e4 FUN_0083b7e4 size=155

char FUN_0083b7e4(int *param_1,int *param_2,int *param_3)

{
  undefined4 uVar1;
  char cVar2;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  
  local_20 = *param_2;
  local_1c = *param_3;
  uVar1 = FUN_0083b0c0(param_1,&local_20,&local_1c);
  if ((char)uVar1 == '\0') {
    return '\0';
  }
  local_18 = local_20;
  local_14 = local_1c;
  if ((((char)param_1[0x17] == '\0') ||
      (((uVar1 = FUN_0083b054(param_1,&local_18,&local_14), (char)uVar1 != '\0' &&
        (local_18 == local_20)) && (local_14 == local_1c)))) ||
     (uVar1 = FUN_0083b0c0(param_1,&local_18,&local_14), (char)uVar1 != '\0')) {
    cVar2 = '\x01';
  }
  else {
    cVar2 = '\0';
  }
  if (cVar2 != '\0') {
    *param_2 = local_18;
    *param_3 = local_14;
  }
  return cVar2;
}

