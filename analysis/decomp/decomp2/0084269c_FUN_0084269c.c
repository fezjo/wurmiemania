// 0084269c FUN_0084269c size=107

undefined4 FUN_0084269c(int param_1,char param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  iVar3 = param_1;
  while( true ) {
    if (iVar3 == *(int *)(*(int *)(param_1 + 0x1c) + 100)) {
      piVar1 = *(int **)(*(int *)(param_1 + 0x1c) + 0x14);
      (**(code **)(*piVar1 + 0x44))(piVar1,&uStack_18);
      piVar1 = *(int **)(*(int *)(param_1 + 0x1c) + 0x14);
      (**(code **)(*piVar1 + 0x8c))(piVar1,&uStack_18);
      if (param_2 == '\x01') {
        uStack_18 = uStack_14;
      }
      else if (param_2 != '\x02') {
        uStack_18 = 0;
      }
      return uStack_18;
    }
    if ((param_2 == *(char *)(*(int *)(iVar3 + 0x14) + 0x10)) && (*(int *)(iVar3 + 0x18) != 0))
    break;
    iVar3 = *(int *)(iVar3 + 0x14);
  }
  uVar2 = FUN_00842ad0(*(int *)(iVar3 + 0x18));
  return uVar2;
}

