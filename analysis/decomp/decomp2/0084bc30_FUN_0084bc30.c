// 0084bc30 FUN_0084bc30 size=179

void FUN_0084bc30(int *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int extraout_ECX;
  
  iVar1 = param_3;
  if (*(int *)(param_3 + 100) != 0) {
    FUN_008490e0((undefined4 *)PTR_PTR_008c40e4);
    iVar1 = extraout_ECX;
  }
  if (param_1[0x17] == 0) {
    iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',iVar1);
    param_1[0x17] = iVar1;
  }
  iVar1 = param_2 + -1;
  if ((-1 < iVar1) && (iVar1 < *(int *)(param_1[0x17] + 8))) {
    iVar2 = FUN_00819334((undefined4 *)param_1[0x17],iVar1);
    if (*(byte *)(param_3 + 0x3f) < *(byte *)(iVar2 + 0x3f)) {
      iVar1 = FUN_00819334((undefined4 *)param_1[0x17],iVar1);
      FUN_0084ba48(param_3,*(byte *)(iVar1 + 0x3f));
    }
  }
  FUN_00849fd8((int)param_1,param_2,*(byte *)(param_3 + 0x3f));
  FUN_008193b0((int *)param_1[0x17],param_2,param_3);
  *(int **)(param_3 + 100) = param_1;
  *(int **)(param_3 + 0x84) = param_1;
  *(code **)(param_3 + 0x80) = FUN_0084bea8;
  if (param_1[0xd] != 0) {
    FUN_00849f08(param_1);
  }
  iVar1 = FUN_0084baa4((int)param_1);
  (**(code **)(*param_1 + 0x3c))(param_1,iVar1 == 1);
  return;
}

