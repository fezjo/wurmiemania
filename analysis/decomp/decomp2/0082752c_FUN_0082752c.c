// 0082752c FUN_0082752c size=75

void FUN_0082752c(int *param_1,undefined *param_2)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_18;
  undefined1 *puStackY_14;
  
  puStackY_14 = (undefined1 *)0x827546;
  piVar1 = FUN_0081bed0((int *)PTR_PTR_00817258,'\x01',param_2,0xffff);
  puStackY_14 = &LAB_00827577;
  uStackY_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_18;
  (**(code **)(*param_1 + 0x58))(param_1,piVar1);
  *in_FS_OFFSET = uStackY_18;
  puStackY_14 = (undefined1 *)0x827576;
  FUN_00803b84(piVar1);
  return;
}

