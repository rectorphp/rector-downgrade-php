<?php

namespace Rector\Tests\DowngradePhp80\Rector\Enum_\DowngradeEnumToConstantListClassRector\Fixture;

/**
 * Direction of travel.
 */
enum Direction
{
    // to the left
    case LEFT;

    case RIGHT;
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Enum_\DowngradeEnumToConstantListClassRector\Fixture;

/**
 * Direction of travel.
 */
class Direction
{
    // to the left
    public const LEFT = 'left';
    public const RIGHT = 'right';
}

?>
