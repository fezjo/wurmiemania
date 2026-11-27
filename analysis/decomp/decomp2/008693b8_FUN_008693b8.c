// 008693b8 FUN_008693b8 size=188

void FUN_008693b8(int *param_1,char param_2,int *param_3)

{
  undefined *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  UINT local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_24 = &LAB_00869474;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_8 = param_3;
  (**(code **)(*param_1 + 4))(param_1,&local_c,4);
  if (param_2 == '\x12') {
    FUN_00805288(local_8,local_c);
    if (local_c != 0) {
      puVar1 = FUN_0080519c((undefined *)*local_8);
      (**(code **)(*param_1 + 4))(param_1,puVar1,local_c * 2);
    }
  }
  else if (param_2 == '\x14') {
    FUN_00804f80(&local_10,local_c);
    if (local_c != 0) {
      iVar2 = thunk_FUN_00804e00(&local_10);
      (**(code **)(*param_1 + 4))(param_1,iVar2,local_c);
      FUN_00868364(local_10,local_8);
    }
  }
  else {
    FUN_0086849c(param_1);
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0086947b;
  puStack_24 = (undefined1 *)0x869473;
  FUN_00804934(&local_10);
  return;
}

