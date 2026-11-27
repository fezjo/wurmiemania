// 0085da94 FUN_0085da94 size=54

uint FUN_0085da94(int param_1)

{
  int iVar1;
  
  if ((*(char *)(param_1 + 0x2036) == '\0') || (*(char *)(param_1 + 0x2035) == '\0')) {
    iVar1 = 0;
  }
  else {
    iVar1 = 1;
  }
  return (&DAT_008c3290)[iVar1] |
         *(uint *)(&DAT_008c3298 + (uint)*(byte *)(*(int *)(param_1 + 0x202c) + 0x30) * 4);
}

