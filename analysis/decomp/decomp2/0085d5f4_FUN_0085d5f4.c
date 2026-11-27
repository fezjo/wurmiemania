// 0085d5f4 FUN_0085d5f4 size=255

void FUN_0085d5f4(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  int local_18;
  int local_14 [2];
  
  iVar1 = FUN_00803d34(param_2,(int)PTR_PTR_0085babc);
  FUN_0085cea4(iVar1,'\0');
  FUN_00804988((int *)(iVar1 + 0x34),*(undefined4 **)(param_1 + 0xc));
  FUN_0085cd54(iVar1,*(int *)(param_1 + 0x14));
  FUN_0085cd78(iVar1,*(int *)(param_1 + 0x18));
  FUN_00817c4c(*(undefined4 *)(param_1 + 0x1c),*(undefined4 *)(param_1 + 0x20),local_14);
  FUN_0085cd8c(iVar1,local_14);
  FUN_00817c4c(*(undefined4 *)(param_1 + 0x24),*(undefined4 *)(param_1 + 0x28),local_14);
  FUN_0085ce18(iVar1,local_14);
  FUN_0085cec0(iVar1,*(int *)(param_1 + 0x2c));
  FUN_0085cee4(iVar1,*(int *)(param_1 + 0x30));
  FUN_0085cef8(iVar1,*(int *)(param_1 + 0x34));
  FUN_0085cf0c(iVar1,*(int *)(param_1 + 0x38));
  FUN_0085cf30(iVar1,*(int *)(param_1 + 0x3c));
  FUN_0085cf58(iVar1,*(int *)(param_1 + 0x40));
  FUN_0085cea4(iVar1,*(char *)(param_1 + 0x10));
  iVar2 = FUN_0081a0a0(*(int *)(param_1 + 0x44));
  if (-1 < iVar2 + -1) {
    local_18 = 0;
    do {
      piVar3 = FUN_0085c4e8((int *)PTR_PTR_0085babc,'\x01',iVar1);
      puVar4 = (undefined4 *)FUN_0081a0a8(*(int *)(param_1 + 0x44),local_18);
      (**(code **)*puVar4)(puVar4,piVar3);
      local_18 = local_18 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

