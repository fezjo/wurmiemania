// 0089f4c8 FUN_0089f4c8 size=80

undefined4 FUN_0089f4c8(void)

{
  bool bVar1;
  bool bVar2;
  undefined3 extraout_var;
  int local_c;
  
  bVar1 = false;
  local_c = 0;
  do {
    bVar2 = FUN_0085dd8c(*(int *)(*(int *)(DAT_008c87b4 + 0x308) + 0x44),local_c);
    if (bVar2) {
      bVar1 = true;
    }
    local_c = local_c + 1;
  } while (local_c != 0x100);
  return CONCAT31(extraout_var,!bVar1);
}

