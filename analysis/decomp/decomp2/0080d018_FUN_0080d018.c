// 0080d018 FUN_0080d018 size=68

bool FUN_0080d018(undefined *param_1,undefined *param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  bool bVar4;
  
  bVar4 = false;
  if (0 < param_3) {
    iVar1 = FUN_00804bf4((int)param_2);
    if (param_3 <= iVar1) {
      uVar2 = FUN_0080cd68(param_2,param_3);
      if ((char)uVar2 == '\0') {
        pcVar3 = FUN_00804df4(param_1);
        pcVar3 = thunk_FUN_00809476(pcVar3,param_2[param_3 + -1]);
        bVar4 = pcVar3 != (char *)0x0;
      }
    }
  }
  return bVar4;
}

