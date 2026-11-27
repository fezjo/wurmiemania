// 0087783c FUN_0087783c size=118

void FUN_0087783c(int param_1,uint *param_2)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  if (*(int *)(param_1 + 0x2c) == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = FUN_00878be4(*(int *)(*(int *)(param_1 + 0x2c) + 0x34),param_2);
  }
  bVar2 = FUN_00877808(iVar3);
  if (bVar2) {
    FUN_00804914("Error: Cyclic material reference detected!");
  }
  FUN_00804988((int *)(param_1 + 0x30),param_2);
  iVar1 = *(int *)(param_1 + 0x38);
  if (iVar3 != iVar1) {
    if (iVar1 != 0) {
      FUN_00878454(iVar1,param_1);
    }
    *(int *)(param_1 + 0x38) = iVar3;
    if (iVar3 != 0) {
      FUN_008783cc(iVar3,param_1);
    }
    FUN_00877e94(param_1);
  }
  return;
}

