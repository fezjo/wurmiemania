// 008155f4 FUN_008155f4 size=98

uint FUN_008155f4(char *param_1,byte *param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (*param_1 == '\x01') {
    uVar1 = FUN_00808d44(param_2);
    return uVar1;
  }
  iVar2 = FUN_008154c4((int)param_1);
  if (*(int *)(iVar2 + 1) < 0) {
    uVar3 = FUN_008089d4((char *)param_2,PTR_s_False_008c2480);
    if ((char)uVar3 == '\0') {
      uVar3 = FUN_008089d4((char *)param_2,PTR_DAT_008c2484);
      if ((char)uVar3 == '\0') {
        uVar1 = FUN_00808d44(param_2);
      }
      else {
        uVar1 = 0xffffffff;
      }
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = FUN_008155a8((int)param_1,(int)param_2);
  }
  return uVar1;
}

