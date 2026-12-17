Name: range
Version: 1.0
Release: alt1

Summary: Print an arithmetic progression of integers
License: Unspecified
Group: Other
Url: https://github.com/TsybikovTumen/linux2026
Source: %{name}-%{version}.tar.gz

BuildRequires: gcc make

%description
Print one integer per line from START up to but excluding STOP.
STEP can be positive or negative.

%prep
%setup -q -c

%build
make CC=gcc

%install
make install DESTDIR="%{buildroot}" BINDIR="%{_bindir}"

%files
%{_bindir}/range
