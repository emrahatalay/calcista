#pragma once

namespace calc::infra {

/// Uygulamanın adı 1.1.0'da "Calculator"dan "Calcista"ya geçti. Eski adla saklanan
/// ayarlar ve geçmiş, yenisi henüz yoksa kopyalanır; eski dosyalar yerinde kalır.
void importLegacyData();

} // namespace calc::infra
