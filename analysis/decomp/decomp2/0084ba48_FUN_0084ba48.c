// 0084ba48 FUN_0084ba48 size=65

void FUN_0084ba48(int param_1,byte param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_2 != *(byte *)(param_1 + 0x3f)) {
    iVar1 = *(int *)(param_1 + 100);
    if (iVar1 != 0) {
      iVar2 = FUN_0084be08(iVar1,param_1);
      FUN_00849fd8(iVar1,iVar2,param_2);
    }
    *(byte *)(param_1 + 0x3f) = param_2;
    if ((*(char *)(param_1 + 0x38) != '\0') && (*(char *)(param_1 + 0x3d) != '\0')) {
      FUN_0084b934(param_1);
    }
  }
  return;
}

