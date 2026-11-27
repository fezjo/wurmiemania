// 0083b4b4 FUN_0083b4b4 size=129

void FUN_0083b4b4(int param_1,int *param_2)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  
  iVar2 = *param_2;
  if (iVar2 == 0xc) {
    puVar3 = FUN_00809524((char *)param_2[2]);
    FUN_00809550(*(int *)(param_1 + 100));
    *(undefined4 **)(param_1 + 100) = puVar3;
    FUN_00839c5c(param_1,*param_2,param_2[1],param_2[2]);
  }
  else if (iVar2 == 0xd) {
    pcVar1 = *(char **)(param_1 + 100);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = "";
    }
    pcVar1 = FUN_0080934c((char *)param_2[2],pcVar1,param_2[1] + -1);
    iVar2 = FUN_008092e8(pcVar1);
    param_2[3] = iVar2;
  }
  else if (iVar2 == 0xe) {
    if (*(char **)(param_1 + 100) == (char *)0x0) {
      param_2[3] = 0;
    }
    else {
      iVar2 = FUN_008092e8(*(char **)(param_1 + 100));
      param_2[3] = iVar2;
    }
  }
  return;
}

