pkgname=kde-extra-dim-overlay
pkgver=1.1.0
pkgrel=1
pkgdesc="Dim the screen below minimum brightness on KDE Plasma (Wayland)"
arch=('x86_64')
license=('MIT')
depends=('qt6-base' 'kglobalaccel' 'layer-shell-qt' 'powerdevil')
makedepends=('cmake')
source=()

build() {
    cmake -S "$startdir" -B "$srcdir/build" -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_BUILD_TYPE=Release
    cmake --build "$srcdir/build"
}

package() {
    DESTDIR="$pkgdir" cmake --install "$srcdir/build"
    install -Dm644 "$startdir/LICENSE" "$pkgdir/usr/share/licenses/$pkgname/LICENSE"
}
