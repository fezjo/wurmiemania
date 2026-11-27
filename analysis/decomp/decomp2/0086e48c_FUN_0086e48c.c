// 0086e48c FUN_0086e48c size=215

void FUN_0086e48c(int *param_1)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  if (param_1[2] != 0) {
    puStack_14 = (undefined1 *)0x86e4b3;
    local_8 = param_1;
    FUN_008194d0(*(int **)(param_1[1] + 0x34),(int)param_1);
    if ((int *)local_8[1] != DAT_008c86c8) {
      if (DAT_008c86c8 == (int *)0x0) {
LAB_0086e4eb:
        local_c = DAT_008c86c8;
        if (DAT_008c86c8 != (int *)0x0) {
          puStack_14 = (undefined1 *)0x86e501;
          FUN_0086e210(DAT_008c86c8);
        }
        puStack_14 = (undefined1 *)0x86e50c;
        FUN_0086e0fc((int *)local_8[1]);
        local_10 = (int *)local_8[1];
        puStack_18 = &LAB_0086e54f;
        uStack_1c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_1c;
        puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
        (**(code **)(*local_8 + 8))();
        *in_FS_OFFSET = uStack_1c;
        puStack_14 = (undefined1 *)0x86e556;
        puStack_18 = (undefined1 *)0x86e540;
        FUN_0086e210(local_10);
        if (local_c != (int *)0x0) {
          puStack_18 = (undefined1 *)0x86e54e;
          FUN_0086e0fc(local_c);
        }
        return;
      }
      puStack_14 = (undefined1 *)0x86e4dd;
      iVar1 = FUN_00819390(DAT_008c86c8[0xc],local_8[1]);
      if (iVar1 < 0) goto LAB_0086e4eb;
    }
    puStack_14 = (undefined1 *)0x86e4e9;
    (**(code **)(*local_8 + 8))();
    local_8[2] = 0;
    local_8[1] = 0;
  }
  return;
}

