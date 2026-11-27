// 00883d34 FUN_00883d34 size=115

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00883d34(int param_1)

{
  char cVar1;
  LARGE_INTEGER local_8;
  
  cVar1 = *(char *)(param_1 + 0x61);
  if (cVar1 == '\0') {
    FUN_0080a648();
  }
  else if (cVar1 == '\x01') {
    QueryPerformanceCounter(&local_8);
  }
  else if (cVar1 != '\x02') {
    FUN_00804914("Assertion failure");
  }
  return;
}

