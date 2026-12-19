# Linux Command-Line Simulator

پروژه پایانی درس برنامه‌نویسی پیشرفته استاد اخوان‌پور — شبیه‌ساز خط فرمان لینوکس در حافظه با C++.

## اعضای تیم و تقسیم کار

### حسام‌الدین خلفانی (`Hossam1385`) — پیاده‌سازی هسته اصلی
1. طراحی و ساخت `FileSystem` و درخت اولیه فایل‌ها و تابع `resolve` (مسیر مطلق، نسبی و `~`)
2. پیاده‌سازی `Shell` پایه، `parse` و `tokenize`
3. پیاده‌سازی دستورهای `pwd`، `cd`، `ls` (`-a` و `-l`)، `file`، `mv`، `nano` و `exit`

### امیرمحمد رضائی پسندیده (`AmirRP86`) — بهبود، تست، معماری و خلاقیت
1. تنظیمات Build (`CMakeLists.txt` و `.gitignore`)
2. رفع باگ‌های `file`، `cd` و `nano`
3. پیاده‌سازی گسترش Wildcard (`*`, `?`, `[]`, `[!]`)
4. بازطراحی شی‌گرا (`File`/`Directory` از `Node`، داده‌های private، تزریق `istream`/`ostream`)
5. نوشتن ۲۳ تست خودکار (`tests/run_tests.sh`)
6. قابلیت خلاقانه `BigDash-color` + تست
7. مستندات `README.md` و نمودار `docs/uml.md`

## اجرا و تست

```bash
cmake -S . -B build && cmake --build build
./build/linux_sim
./tests/run_tests.sh