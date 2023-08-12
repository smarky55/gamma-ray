#include "BVHEntityCollection.h"

using namespace gamma;

BVHEntityCollection::BVHEntityCollection(std::initializer_list<std::shared_ptr<Entity>> iList)
    : BVHEntityCollection(iList.begin(), iList.end()) {
}

template <std::random_access_iterator IterT>
BVHEntityCollection::BVHEntityCollection(IterT begin, IterT end) {
  static constexpr std::array compareFunctions = {compareX, compareY, compareZ};
  std::vector<std::shared_ptr<Entity>> entities{begin, end};

  const auto compare = compareFunctions[Util::randomInt(0, 3)];

  if (entities.size() == 1) {
    m_left = entities[0];
  } else if (entities.size() == 2) {
    if (compare(entities[0], entities[1])) {
      m_left = entities[0];
      m_right = entities[1];
    } else {
      m_left = entities[1];
      m_right = entities[0];
    }
  } else {
    // Sort entities
    std::ranges::sort(entities, compare);

    // Split into branches
    const int midIndex = static_cast<int>(entities.size()) / 2;
    m_left = std::make_shared<BVHEntityCollection>(entities.begin(), entities.begin() + midIndex);
    m_right = std::make_shared<BVHEntityCollection>(entities.begin() + midIndex, entities.end());
  }

  m_boundingBox =
      m_right ? AABB(m_left->boundingBox(), m_right->boundingBox()) : m_left->boundingBox();
}

std::optional<Hit> BVHEntityCollection::hit(const Ray& ray, const Interval& tInterval) const {
  if (!m_boundingBox.hit(ray, tInterval)) {
    return std::nullopt;
  }

  std::optional<Hit> left = m_left->hit(ray, tInterval);
  std::optional<Hit> right =
      m_right ? m_right->hit(ray, left ? Interval(tInterval.min, left->t) : tInterval)
              : std::nullopt;

  return right ? right : left;
}

AABB BVHEntityCollection::boundingBox() const {
  return m_boundingBox;
}

bool BVHEntityCollection::compareX(
    const std::shared_ptr<Entity>& left, const std::shared_ptr<Entity>& right) {
  return left->boundingBox().x().min < right->boundingBox().x().min;
}

bool BVHEntityCollection::compareY(
    const std::shared_ptr<Entity>& left, const std::shared_ptr<Entity>& right) {
  return left->boundingBox().y().min < right->boundingBox().y().min;
}

bool BVHEntityCollection::compareZ(
    const std::shared_ptr<Entity>& left, const std::shared_ptr<Entity>& right) {
  return left->boundingBox().z().min < right->boundingBox().z().min;
}
