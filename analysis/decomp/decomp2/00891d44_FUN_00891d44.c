// 00891d44 FUN_00891d44 size=221

void FUN_00891d44(int param_1,int *param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_4c;
  undefined1 local_48;
  undefined1 local_44 [12];
  undefined4 local_38;
  undefined1 local_34;
  undefined4 local_30;
  undefined1 local_2c;
  undefined4 local_28;
  undefined1 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  int local_18;
  undefined1 local_14;
  undefined1 *local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puStack_5c = local_44 + 0x40;
  local_8 = 0;
  puStack_60 = &LAB_00891e21;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  if (*(int *)(param_1 + 0x10) == 0) {
    local_4c = *(undefined4 *)(param_1 + 0xc);
    local_48 = 0xb;
    FUN_008099e0((byte *)"%s (empty)",&local_4c,0,param_2);
  }
  else {
    iVar1 = *(int *)(*(int *)(param_1 + 0x10) + 0xc);
    if (*(int *)(iVar1 + 0xc) < 2) {
      puStack_5c = local_44 + 0x40;
      FUN_00804934(&local_8);
    }
    else {
      puStack_5c = local_44 + 0x40;
      FUN_008049cc(&local_8,0x891e38);
    }
    local_38 = *(undefined4 *)(param_1 + 0xc);
    local_34 = 0xb;
    local_30 = *(undefined4 *)(iVar1 + 8);
    local_2c = 0;
    local_28 = *(undefined4 *)(iVar1 + 0x10);
    local_24 = 0;
    local_20 = *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x10) + 0xc) + 0xc);
    local_1c = 0;
    local_18 = local_8;
    local_14 = 0xb;
    FUN_00891e84(param_1);
    local_10 = local_44;
    local_c = 3;
    FUN_008099e0((byte *)"%s (%d Hz, %d bits, %d channel%s, %.2f sec)",&local_38,5,param_2);
  }
  *in_FS_OFFSET = uStack_64;
  puStack_5c = &LAB_00891e28;
  puStack_60 = (undefined1 *)0x891e20;
  FUN_00804934(&local_8);
  return;
}

