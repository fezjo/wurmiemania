// 0085cb64 FUN_0085cb64 size=222

void FUN_0085cb64(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined1 *puVar4;
  undefined1 local_8 [4];
  
  puVar4 = local_8 + 4;
  FUN_0085c4d8(*(int *)(param_1 + 0x4c));
  FUN_0085c4d8(*(int *)(param_1 + 0x50));
  iVar2 = *(int *)(*(int *)(param_1 + 4) + 0x6c);
  if ((((iVar2 != 0) && (*(int *)(iVar2 + 0x2028) != 0)) && (*(char *)(iVar2 + 0x2036) != '\0')) &&
     ((*(char *)(iVar2 + 0x2035) != '\0' && (*(char *)(param_1 + 0x28) != '\0')))) {
    FUN_0085c898(param_1);
    cVar1 = *(char *)(param_1 + 0x28);
    if (cVar1 == '\x01') {
      FUN_0085ca98(PTR_DAT_008c40f4,*(int *)(param_1 + 0x4c),extraout_ECX,(int)(local_8 + 4));
    }
    else if (cVar1 == '\x02') {
      FUN_0085caec(3,*(int *)(param_1 + 0x4c),extraout_ECX,(int)(local_8 + 4));
    }
    else if (cVar1 == '\x03') {
      FUN_0085caec(4,*(int *)(param_1 + 0x4c),extraout_ECX,(int)(local_8 + 4));
      FUN_0085caec(4,*(int *)(param_1 + 0x50),puVar4,(int)(local_8 + 4));
    }
    uVar3 = FUN_0085ccb4(param_1);
    if (((char)uVar3 != '\0') && (*(int *)(param_1 + 0x44) == -1)) {
      FUN_0085cff8(param_1);
    }
  }
  return;
}

