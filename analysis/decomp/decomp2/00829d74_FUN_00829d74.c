// 00829d74 FUN_00829d74 size=200

void FUN_00829d74(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffff84;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined4 local_5c [21];
  int *local_8;
  
  local_8 = param_1;
  if (param_2 != (int *)0x0) {
    uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00823e9c);
    if ((char)uVar1 == '\0') {
      FUN_0081995c(local_8,param_2);
      return;
    }
  }
  puStack_6c = (undefined1 *)0x829da4;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_008c58a8);
  puStack_6c = &LAB_00829e2c;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  if (param_2 == (int *)0x0) {
    FUN_0080315c(local_5c,0x54,0);
    in_stack_ffffff84 = 0;
    FUN_0082a7a4((int)local_8,0,0,(int *)0x0,0,local_5c);
  }
  else {
    FUN_00829228(param_2[10]);
    FUN_0082922c((int *)local_8[10]);
    local_8[10] = param_2[10];
    *(undefined1 *)((int)local_8 + 0x21) = *(undefined1 *)((int)param_2 + 0x21);
    local_8[0xd] = param_2[0xd];
    *(char *)(local_8 + 0xe) = (char)param_2[0xe];
  }
  *in_FS_OFFSET = in_stack_ffffff84;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_008c58a8);
  return;
}

