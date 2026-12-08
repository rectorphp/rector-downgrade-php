<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$replace = str_replace(?, replace: 'b', ...);

?>
-----
<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$replace = (fn($search, ...$args) => str_replace($search, ...$args, replace: 'b'));

?>
