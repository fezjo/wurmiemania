// 0087cf6c FUN_0087cf6c size=80

void FUN_0087cf6c(int *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_18;
  undefined1 *puStackY_14;
  
  puStackY_14 = (undefined1 *)0x87cf86;
  piVar1 = FUN_0081c5b4((int *)PTR_PTR_00817720,'\x01',param_2,0x4000);
  puStackY_14 = &LAB_0087cfbc;
  uStackY_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_18;
  iVar2 = FUN_0087ebe8(param_1);
  FUN_0086f80c(iVar2,(int)piVar1);
  *in_FS_OFFSET = uStackY_18;
  puStackY_14 = (undefined1 *)0x87cfbb;
  FUN_00803b84(piVar1);
  return;
}

