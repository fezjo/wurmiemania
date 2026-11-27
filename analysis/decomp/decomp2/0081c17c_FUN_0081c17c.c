// 0081c17c FUN_0081c17c size=72

void FUN_0081c17c(int *param_1,undefined *param_2)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_18;
  undefined1 *puStackY_14;
  
  puStackY_14 = (undefined1 *)0x81c193;
  piVar1 = FUN_0081bed0((int *)PTR_PTR_00817258,'\x01',param_2,0x20);
  puStackY_14 = &LAB_0081c1c4;
  uStackY_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_18;
  FUN_0081c144(param_1,piVar1,extraout_ECX);
  *in_FS_OFFSET = uStackY_18;
  puStackY_14 = (undefined1 *)0x81c1c3;
  FUN_00803b84(piVar1);
  return;
}

