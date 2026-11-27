// 0081969c FUN_0081969c size=124

void FUN_0081969c(int param_1,int param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x8196ae;
  FUN_00819724(param_1);
  puStack_14 = &LAB_00819718;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(char *)(param_1 + 0x20) != '\x01') {
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    iVar1 = FUN_00819390(*(int *)(param_1 + 4),param_2);
    if (iVar1 != -1) {
      if (*(char *)(param_1 + 0x20) == '\x02') {
        FUN_00819270(**(undefined4 **)(param_1 + 4),(undefined4 *)PTR_PTR_008c3d3c,param_2);
      }
      goto LAB_00819702;
    }
  }
  FUN_00819188(*(int **)(param_1 + 4),param_2);
LAB_00819702:
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0081971f;
  puStack_14 = (undefined1 *)0x819717;
  FUN_00819788(param_1);
  return;
}

