// 008049f8 FUN_008049f8 size=43

undefined4 * FUN_008049f8(int param_1)

{
  uint uVar1;
  undefined4 *puVar2;
  
  if (param_1 < 1) {
    return (undefined4 *)0x0;
  }
  uVar1 = param_1 + 10U & 0xfffffffe;
  puVar2 = (undefined4 *)FUN_0080273c(uVar1);
  *(undefined2 *)((uVar1 - 2) + (int)puVar2) = 0;
  puVar2[1] = param_1;
  *puVar2 = 1;
  return puVar2 + 2;
}

