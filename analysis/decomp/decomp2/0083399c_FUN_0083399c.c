// 0083399c FUN_0083399c size=141

void FUN_0083399c(int *param_1,int param_2)

{
  int *piVar1;
  char cVar2;
  undefined2 extraout_var;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_00833a29;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (param_1[0x5a] != 0) {
    cVar2 = (**(code **)(*param_1 + 0x50))();
    if ((cVar2 != '\0') && ((char)param_1[0x5c] != '\0')) {
      FUN_0083a0ac((int)param_1,&local_8);
      cVar2 = FUN_00850978(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 4)),local_8);
      if (cVar2 != '\0') {
        piVar1 = (int *)param_1[0x5a];
        cVar2 = FUN_00803d80(piVar1,extraout_EDX,extraout_ECX);
        if (cVar2 != '\0') {
          (**(code **)(*piVar1 + 0xc4))();
          *(undefined4 *)(param_2 + 0xc) = 1;
        }
      }
    }
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00833a30;
  puStack_1c = (undefined1 *)0x833a28;
  FUN_00804934(&local_8);
  return;
}

