// 00827640 FUN_00827640 size=221

void FUN_00827640(int *param_1,char param_2)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined *puVar2;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 in_stack_ffffffd4;
  undefined4 in_stack_ffffffd8;
  undefined4 *local_14;
  undefined4 *local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  uVar1 = 0;
  local_8 = (undefined4 *)0x0;
  local_c = (undefined4 *)0x0;
  local_10 = (undefined4 *)0x0;
  local_14 = (undefined4 *)0x0;
  if (param_2 != '\0') {
    puStack_30 = (undefined1 *)0x827657;
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,0,in_stack_ffffffd4,in_stack_ffffffd8);
    uVar1 = extraout_ECX;
  }
  puStack_34 = &LAB_0082771d;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00803b54(param_1,'\0',uVar1);
  uVar1 = 0;
  puVar2 = PTR_PTR_00823d5c;
  FUN_00806798((undefined4 *)PTR_PTR_008c3e0c,&local_8);
  FUN_008277c0(param_1,&DAT_0082774c,local_8,puVar2,uVar1);
  uVar1 = 0;
  puVar2 = PTR_PTR_00823d5c;
  FUN_00806798((undefined4 *)PTR_PTR_008c3bdc,(int *)&local_c);
  FUN_008277c0(param_1,&DAT_00827758,local_c,puVar2,uVar1);
  uVar1 = 0;
  puVar2 = PTR_PTR_00823fe0;
  FUN_00806798((undefined4 *)PTR_PTR_008c3bd8,(int *)&local_10);
  FUN_008277c0(param_1,&DAT_00827764,local_10,puVar2,uVar1);
  uVar1 = 0;
  puVar2 = PTR_PTR_00823e9c;
  FUN_00806798((undefined4 *)PTR_PTR_008c3bd4,(int *)&local_14);
  FUN_008277c0(param_1,&LAB_00827770,local_14,puVar2,uVar1);
  *in_FS_OFFSET = puVar2;
  FUN_00804958((int *)&local_14,4);
  return;
}

